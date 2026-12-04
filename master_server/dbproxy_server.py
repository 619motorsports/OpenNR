"""WON2 DBProxy Server (TCP 15400, service type 0x0E).

Wire-compatible with NR2003.exe:
  - DBProxyOp::GetNextRequest (0x006985C0) / CheckResponse (0x006986F0)
  - request_game_view_histories_00624fa0 (msgType=0x3ED, subMsg=1)
  - game_view_histories_complete_00625230
  - request_game_view_summaries_00625710 (msgType=0x3ED, subMsg=3)
"""

from __future__ import annotations

import asyncio
import logging
from typing import Optional

from .protocol import (
    HDR_ENCRYPTED_MSG,
    HDR_SMALL_MSG,
    PeerAuthResponder,
    PeerAuthSession,
    ReadBuffer,
    SVC_DB_PROXY,
    WriteBuffer,
    read_won_frame,
    write_won_frame,
)
from .storage import MasterStorage

log = logging.getLogger("nr2003.dbproxy")

MSG_TYPE_NR2003_RANKINGS = 0x03ED
SUBMSG_GET_HISTORIES = 1
SUBMSG_GET_HISTORIES_REPLY = 2
SUBMSG_PUT_SUMMARIES = 3
SUBMSG_PUT_SUMMARIES_REPLY = 4


class DBProxyServer:
    """Async TCP WON2 DBProxy Server (default port 15400)."""

    def __init__(
        self,
        host: str,
        port: int,
        storage: MasterStorage,
        peer_auth: PeerAuthResponder,
    ) -> None:
        self.host = host
        self.port = port
        self.storage = storage
        self.peer_auth = peer_auth
        self._server: Optional[asyncio.AbstractServer] = None

    async def start(self) -> None:
        self._server = await asyncio.start_server(self._handle_client, self.host, self.port)
        log.info("DBProxyServer listening on %s:%d", self.host, self.port)

    async def stop(self) -> None:
        if self._server is not None:
            self._server.close()
            await self._server.wait_closed()
            self._server = None

    async def _handle_client(
        self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter
    ) -> None:
        peer = writer.get_extra_info("peername")
        session: Optional[PeerAuthSession] = None
        try:
            while True:
                frame = await read_won_frame(reader, length_field_size=4)
                if frame is None:
                    break
                if not frame:
                    continue

                if self.peer_auth.is_peer_auth_packet(frame):
                    reply, session, _ = self.peer_auth.handle_packet(frame, session)
                    await write_won_frame(writer, reply, length_field_size=4)
                    continue

                encrypted = False
                inner = frame
                if frame[0] == HDR_ENCRYPTED_MSG and session and session.blowfish:
                    rb_env = ReadBuffer(frame)
                    _hdr = rb_env.read_byte()
                    _sid = rb_env.read_short()
                    inner = session.blowfish.decrypt_won(rb_env.read_bytes(rb_env.remaining))
                    encrypted = True

                reply = self._dispatch(inner)
                if reply is not None:
                    if encrypted and session and session.blowfish:
                        env = WriteBuffer()
                        env.write_byte(HDR_ENCRYPTED_MSG)
                        env.write_short(session.session_id)
                        env.write_bytes(session.blowfish.encrypt_won(reply))
                        reply = env.to_bytes()
                    await write_won_frame(writer, reply, length_field_size=4)
        except Exception as exc:
            log.debug("DBProxyServer client %s closed: %s", peer, exc)
        finally:
            writer.close()
            try:
                await writer.wait_closed()
            except Exception:
                pass

    def _dispatch(self, payload: bytes) -> Optional[bytes]:
        rb = ReadBuffer(payload)
        hdr = rb.read_byte()
        if hdr != HDR_SMALL_MSG:
            return None
        svc = rb.read_short()
        if svc != SVC_DB_PROXY:
            return None
        msg_type = rb.read_short()
        sub_msg = rb.read_short()
        body = rb.read_bytes(rb.remaining)

        if msg_type == MSG_TYPE_NR2003_RANKINGS and sub_msg == SUBMSG_GET_HISTORIES:
            return self._handle_get_histories(body)
        if msg_type == MSG_TYPE_NR2003_RANKINGS and sub_msg == SUBMSG_PUT_SUMMARIES:
            return self._handle_put_summaries(body)

        return self._wrap_reply(msg_type, sub_msg + 1, 0, "", b"")

    def _handle_get_histories(self, body: bytes) -> bytes:
        """Matches request_game_view_histories_00624fa0 & game_view_histories_complete_00625230."""
        rb = ReadBuffer(body)
        _version = rb.read_byte()
        count = rb.read_byte()
        driver_ids = [rb.read_long() for _ in range(count)]

        out = WriteBuffer()
        out.write_byte(1)      # has_hist = 1
        out.write_byte(count)  # count
        for uid in driver_ids:
            hist = self.storage.get_driver_history(uid)
            out.write_long(hist.starts)
            out.write_long(hist.finishes)
            out.write_long(hist.laps)
            out.write_long(hist.incidents)
            out.write_long(hist.reserved)
            for t in range(4):
                out.write_byte(hist.ratings[t])
            for t in range(4):
                for k in range(9):
                    out.write_short(hist.points[t][k])

        log.debug("DBProxy GetHistories for %d drivers", count)
        return self._wrap_reply(
            MSG_TYPE_NR2003_RANKINGS, SUBMSG_GET_HISTORIES_REPLY, 0, "", out.to_bytes()
        )

    def _handle_put_summaries(self, body: bytes) -> bytes:
        """Matches request_game_view_summaries_00625710."""
        rb = ReadBuffer(body)
        track_type = rb.read_byte()
        _race_id = rb.read_long()
        count = rb.read_byte()
        for _ in range(count):
            uid = rb.read_long()
            finished = rb.read_byte()
            laps = rb.read_long()
            incidents = rb.read_long()
            rating = rb.read_byte()
            last_pts = rb.read_short()
            self.storage.record_race_summary(
                user_id=uid,
                track_type=track_type,
                finished=finished,
                laps=laps,
                incidents=incidents,
                rating=rating,
                last_pts=last_pts,
            )
        log.info("DBProxy PutSummaries recorded %d driver results (track_type=%d)", count, track_type)
        return self._wrap_reply(
            MSG_TYPE_NR2003_RANKINGS, SUBMSG_PUT_SUMMARIES_REPLY, 0, "", b""
        )

    @staticmethod
    def _wrap_reply(
        msg_type: int, sub_msg: int, status: int, status_text: str, payload: bytes
    ) -> bytes:
        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_DB_PROXY)
        wb.write_short(msg_type)
        wb.write_short(sub_msg)
        wb.write_signed_short(status)
        wb.write_ascii(status_text, 2)
        wb.write_byte(0x80)  # seq < 0 (signed int8 = -128): final packet
        wb.write_bytes(payload)
        return wb.to_bytes()
