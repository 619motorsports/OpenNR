"""WON2 RoutingServerG2 (TitanRoutingServerG2, TCP 15300, 2-byte length prefix).

Supports NR2003 chat/arena lobby:
  - PeerAuth (svc 0xCB)
  - RoutingRegisterClient (0x006A7C80)
  - Group management (CreateGroup, JoinGroup, LeaveGroup, GetGroupList, GetClientList)
  - Room chat & private whispers (PeerChat event 39)
  - Broadcast events matching NR2003 0x00756700 callback table:
    6=GroupFlags, 7=ClientJoinedGroup, 8=ClientJoinedServer, 9=ClientLeftGroup,
    10=ClientLeftServer, 13=DataObject, 20=GroupCreated, 39=PeerChat
"""

from __future__ import annotations

import asyncio
import logging
from dataclasses import dataclass, field
from typing import Dict, Optional, Set

from .protocol import (
    HDR_ENCRYPTED_MSG,
    HDR_SMALL_MSG,
    PeerAuthResponder,
    PeerAuthSession,
    ReadBuffer,
    SVC_ROUTING_G2,
    WriteBuffer,
    read_won_frame,
    write_won_frame,
)

log = logging.getLogger("nr2003.routing")

# RoutingG2 Request/Reply Message IDs
RMSG_STATUS_REPLY = 1
RMSG_REGISTER_CLIENT = 2
RMSG_CREATE_GROUP = 4
RMSG_JOIN_GROUP = 5
RMSG_LEAVE_GROUP = 6
RMSG_GET_GROUP_LIST = 11
RMSG_GET_CLIENT_LIST = 12
RMSG_SEND_CHAT = 38

# RoutingG2 Broadcast Event IDs (matching NR2003 game_view_pending_callbacks_00756700)
REVT_GROUP_FLAGS = 6
REVT_CLIENT_JOINED_GROUP = 7
REVT_CLIENT_JOINED_SERVER = 8
REVT_CLIENT_LEFT_GROUP = 9
REVT_CLIENT_LEFT_SERVER = 10
REVT_DATA_OBJECT = 13
REVT_GROUP_CREATED = 20
REVT_PEER_CHAT = 39


@dataclass
class RoutingClient:
    client_id: int
    name: str
    writer: asyncio.StreamWriter
    session: Optional[PeerAuthSession] = None
    encrypted: bool = False
    groups: Set[int] = field(default_factory=set)


@dataclass
class RoutingGroup:
    group_id: int
    name: str
    password: str = ""
    flags: int = 0
    members: Set[int] = field(default_factory=set)


class RoutingServer:
    """Async TCP WON2 TitanRoutingServerG2 (default port 15300)."""

    def __init__(self, host: str, port: int, peer_auth: PeerAuthResponder) -> None:
        self.host = host
        self.port = port
        self.peer_auth = peer_auth
        self._server: Optional[asyncio.AbstractServer] = None
        self._next_client_id = 1
        self._next_group_id = 2
        self.clients: Dict[int, RoutingClient] = {}
        self.groups: Dict[int, RoutingGroup] = {
            1: RoutingGroup(group_id=1, name="Main Lobby", flags=0),
        }

    async def start(self) -> None:
        self._server = await asyncio.start_server(self._handle_client, self.host, self.port)
        log.info("RoutingServerG2 listening on %s:%d", self.host, self.port)

    async def stop(self) -> None:
        if self._server is not None:
            self._server.close()
            await self._server.wait_closed()
            self._server = None

    async def _send(self, client: RoutingClient, payload: bytes) -> None:
        out = payload
        if client.encrypted and client.session and client.session.blowfish:
            env = WriteBuffer()
            env.write_byte(HDR_ENCRYPTED_MSG)
            env.write_short(client.session.session_id)
            env.write_bytes(client.session.blowfish.encrypt_won(payload))
            out = env.to_bytes()
        try:
            await write_won_frame(client.writer, out, length_field_size=2)
        except Exception:
            pass

    async def _broadcast(self, payload: bytes, exclude_id: Optional[int] = None) -> None:
        for cid, c in list(self.clients.items()):
            if exclude_id is not None and cid == exclude_id:
                continue
            await self._send(c, payload)

    async def _broadcast_group(self, group_id: int, payload: bytes) -> None:
        grp = self.groups.get(group_id)
        if grp is None:
            return
        for cid in list(grp.members):
            c = self.clients.get(cid)
            if c is not None:
                await self._send(c, payload)

    async def _handle_client(
        self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter
    ) -> None:
        peer = writer.get_extra_info("peername")
        session: Optional[PeerAuthSession] = None
        client: Optional[RoutingClient] = None
        try:
            while True:
                frame = await read_won_frame(reader, length_field_size=2)
                if frame is None:
                    break
                if not frame:
                    continue

                if self.peer_auth.is_peer_auth_packet(frame):
                    reply, session, _ = self.peer_auth.handle_packet(frame, session)
                    await write_won_frame(writer, reply, length_field_size=2)
                    continue

                encrypted = False
                inner = frame
                if frame[0] == HDR_ENCRYPTED_MSG and session and session.blowfish:
                    rb_env = ReadBuffer(frame)
                    _hdr = rb_env.read_byte()
                    _sid = rb_env.read_short()
                    inner = session.blowfish.decrypt_won(rb_env.read_bytes(rb_env.remaining))
                    encrypted = True

                rb = ReadBuffer(inner)
                hdr = rb.read_byte()
                if hdr != HDR_SMALL_MSG:
                    continue
                svc = rb.read_short()
                msg = rb.read_short()
                if svc != SVC_ROUTING_G2:
                    continue

                if msg == RMSG_REGISTER_CLIENT:
                    name = rb.read_wstring(2)
                    _pass = rb.read_wstring(2) if rb.remaining >= 2 else ""
                    cid = self._next_client_id
                    self._next_client_id += 1
                    client = RoutingClient(
                        client_id=cid,
                        name=name or f"Driver{cid}",
                        writer=writer,
                        session=session,
                        encrypted=encrypted,
                    )
                    self.clients[cid] = client
                    log.info("Lobby client registered: %r (id=%d)", client.name, cid)

                    rep = WriteBuffer()
                    rep.write_byte(HDR_SMALL_MSG)
                    rep.write_short(SVC_ROUTING_G2)
                    rep.write_short(RMSG_STATUS_REPLY)
                    rep.write_signed_short(0)
                    rep.write_short(cid)
                    await self._send(client, rep.to_bytes())

                    ev = WriteBuffer()
                    ev.write_byte(HDR_SMALL_MSG)
                    ev.write_short(SVC_ROUTING_G2)
                    ev.write_short(REVT_CLIENT_JOINED_SERVER)
                    ev.write_short(cid)
                    ev.write_wstring(client.name, 2)
                    await self._broadcast(ev.to_bytes(), exclude_id=cid)

                elif msg == RMSG_CREATE_GROUP and client is not None:
                    gname = rb.read_wstring(2)
                    gpass = rb.read_wstring(2) if rb.remaining >= 2 else ""
                    gid = self._next_group_id
                    self._next_group_id += 1
                    grp = RoutingGroup(group_id=gid, name=gname or f"Room{gid}", password=gpass)
                    grp.members.add(client.client_id)
                    client.groups.add(gid)
                    self.groups[gid] = grp

                    rep = WriteBuffer()
                    rep.write_byte(HDR_SMALL_MSG)
                    rep.write_short(SVC_ROUTING_G2)
                    rep.write_short(RMSG_STATUS_REPLY)
                    rep.write_signed_short(0)
                    rep.write_short(gid)
                    await self._send(client, rep.to_bytes())

                    ev = WriteBuffer()
                    ev.write_byte(HDR_SMALL_MSG)
                    ev.write_short(SVC_ROUTING_G2)
                    ev.write_short(REVT_GROUP_CREATED)
                    ev.write_short(gid)
                    ev.write_wstring(grp.name, 2)
                    await self._broadcast(ev.to_bytes())

                elif msg == RMSG_JOIN_GROUP and client is not None:
                    gid = rb.read_short()
                    gpass = rb.read_wstring(2) if rb.remaining >= 2 else ""
                    grp = self.groups.get(gid)
                    if grp is None:
                        await self._send(client, self._status_reply(-1))
                    elif grp.password and grp.password != gpass:
                        await self._send(client, self._status_reply(-2))
                    else:
                        grp.members.add(client.client_id)
                        client.groups.add(gid)
                        await self._send(client, self._status_reply(0))
                        ev = WriteBuffer()
                        ev.write_byte(HDR_SMALL_MSG)
                        ev.write_short(SVC_ROUTING_G2)
                        ev.write_short(REVT_CLIENT_JOINED_GROUP)
                        ev.write_short(gid)
                        ev.write_short(client.client_id)
                        ev.write_wstring(client.name, 2)
                        await self._broadcast_group(gid, ev.to_bytes())

                elif msg == RMSG_LEAVE_GROUP and client is not None:
                    gid = rb.read_short()
                    grp = self.groups.get(gid)
                    if grp is not None and client.client_id in grp.members:
                        grp.members.discard(client.client_id)
                        client.groups.discard(gid)
                        ev = WriteBuffer()
                        ev.write_byte(HDR_SMALL_MSG)
                        ev.write_short(SVC_ROUTING_G2)
                        ev.write_short(REVT_CLIENT_LEFT_GROUP)
                        ev.write_short(gid)
                        ev.write_short(client.client_id)
                        await self._broadcast_group(gid, ev.to_bytes())
                    await self._send(client, self._status_reply(0))

                elif msg == RMSG_GET_GROUP_LIST and client is not None:
                    rep = WriteBuffer()
                    rep.write_byte(HDR_SMALL_MSG)
                    rep.write_short(SVC_ROUTING_G2)
                    rep.write_short(RMSG_STATUS_REPLY)
                    rep.write_signed_short(0)
                    rep.write_short(len(self.groups))
                    for grp in self.groups.values():
                        rep.write_short(grp.group_id)
                        rep.write_wstring(grp.name, 2)
                        rep.write_short(len(grp.members))
                    await self._send(client, rep.to_bytes())

                elif msg == RMSG_GET_CLIENT_LIST and client is not None:
                    rep = WriteBuffer()
                    rep.write_byte(HDR_SMALL_MSG)
                    rep.write_short(SVC_ROUTING_G2)
                    rep.write_short(RMSG_STATUS_REPLY)
                    rep.write_signed_short(0)
                    rep.write_short(len(self.clients))
                    for c in self.clients.values():
                        rep.write_short(c.client_id)
                        rep.write_wstring(c.name, 2)
                    await self._send(client, rep.to_bytes())

                elif msg == RMSG_SEND_CHAT and client is not None:
                    target_id = rb.read_short()
                    chat_flags = rb.read_byte()
                    text = rb.read_wstring(2)
                    ev = WriteBuffer()
                    ev.write_byte(HDR_SMALL_MSG)
                    ev.write_short(SVC_ROUTING_G2)
                    ev.write_short(REVT_PEER_CHAT)
                    ev.write_short(client.client_id)
                    ev.write_short(target_id)
                    ev.write_byte(chat_flags)
                    ev.write_wstring(text, 2)
                    if target_id in self.groups:
                        await self._broadcast_group(target_id, ev.to_bytes())
                    elif target_id in self.clients:
                        await self._send(self.clients[target_id], ev.to_bytes())
                    else:
                        await self._broadcast(ev.to_bytes())
                elif client is not None:
                    await self._send(client, self._status_reply(0))
        except Exception as exc:
            log.debug("RoutingServer client %s closed: %s", peer, exc)
        finally:
            if client is not None:
                self.clients.pop(client.client_id, None)
                for gid in list(client.groups):
                    grp = self.groups.get(gid)
                    if grp is not None:
                        grp.members.discard(client.client_id)
                        ev = WriteBuffer()
                        ev.write_byte(HDR_SMALL_MSG)
                        ev.write_short(SVC_ROUTING_G2)
                        ev.write_short(REVT_CLIENT_LEFT_GROUP)
                        ev.write_short(gid)
                        ev.write_short(client.client_id)
                        await self._broadcast_group(gid, ev.to_bytes())
                ev = WriteBuffer()
                ev.write_byte(HDR_SMALL_MSG)
                ev.write_short(SVC_ROUTING_G2)
                ev.write_short(REVT_CLIENT_LEFT_SERVER)
                ev.write_short(client.client_id)
                await self._broadcast(ev.to_bytes())
            writer.close()
            try:
                await writer.wait_closed()
            except Exception:
                pass

    @staticmethod
    def _status_reply(status: int) -> bytes:
        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_ROUTING_G2)
        wb.write_short(RMSG_STATUS_REPLY)
        wb.write_signed_short(status)
        return wb.to_bytes()
