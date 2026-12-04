"""WON2 Directory Server (TCP 15101, service type 2).

Wire-compatible with NR2003.exe:
  - GetDirOp:        0x006474E0 / dir_entity_pack_00645730 / dir_entity_unpack_00644530
  - AddEntityOp:     0x00643E50 / 0x00644030 (msgs 0xD6 Dir, 0xD7 Service)
  - RemoveEntityOp:  0x00649820 / 0x00649970 (msgs 0xD0 Dir, 0xD1 Service)
  - RenewEntityOp:   msgs 0xD4 Dir, 0xD5 Service
  - DataObject ops:  msgs 0xCE, 0xCF, 0xD8, 0xD9
  - PeerAuth:        svc 0xCB
"""

from __future__ import annotations

import asyncio
import logging
import time
from dataclasses import dataclass, field
from typing import Dict, List, Optional, Set, Tuple

from .protocol import (
    HDR_ENCRYPTED_MSG,
    HDR_SMALL_MSG,
    PeerAuthResponder,
    PeerAuthSession,
    ReadBuffer,
    SVC_DIR_SERVER,
    WriteBuffer,
    pack_net_address,
    read_won_frame,
    unpack_net_address,
    write_won_frame,
)

log = logging.getLogger("nr2003.dir")

# DirServer Message Types (svc = 2)
MSG_STATUS_REPLY = 1
MSG_GET_DIR_REPLY = 3
MSG_GET_DIR = 0x67
MSG_SET_DATA_OBJS_DIR = 0xCE
MSG_SET_DATA_OBJS_SVC = 0xCF
MSG_REMOVE_DIR = 0xD0
MSG_REMOVE_SVC = 0xD1
MSG_RENEW_DIR = 0xD4
MSG_RENEW_SVC = 0xD5
MSG_ADD_DIR = 0xD6
MSG_ADD_SVC = 0xD7
MSG_MODIFY_DATA_OBJS_DIR = 0xD8
MSG_MODIFY_DATA_OBJS_SVC = 0xD9

# GetDirectory flags (matching dir_entity_unpack_00644530)
DIR_GF_DECOMPROOT = 0x00000001
DIR_GF_DECOMPRECURSIVE = 0x00000002
DIR_GF_DECOMPSERVICES = 0x00000004
DIR_GF_ADDTYPE = 0x00000010
DIR_GF_ADDDISPLAYNAME = 0x00000020
DIR_GF_ADDLIFESPAN = 0x00000040
DIR_GF_ADDCREATED = 0x00000080
DIR_GF_ADDTOUCHED = 0x00000100
DIR_GF_ADDDOTYPE = 0x00000200
DIR_GF_ADDDODATA = 0x00000400
DIR_GF_ADDDATAOBJECTS = 0x00000800
DIR_GF_ADDACLS = 0x00001000
DIR_GF_ADDCRC = 0x00002000
DIR_GF_ADDCREATEIP = 0x00004000
DIR_GF_ADDTOUCHIP = 0x00008000
DIR_GF_DIRADDPATH = 0x00010000
DIR_GF_DIRADDNAME = 0x00020000
DIR_GF_DIRADDVISIBLE = 0x00040000
DIR_GF_SERVADDPATH = 0x01000000
DIR_GF_SERVADDNAME = 0x02000000
DIR_GF_SERVADDNETADDR = 0x04000000


@dataclass
class DirEntity:
    is_service: bool
    path: str                  # Parent directory path, e.g. "/TitanServers/Auth"
    name: str                  # Service or directory name
    display_name: str = ""
    net_addr: bytes = b""      # 6-byte NetAddress (for services)
    lifespan: int = 0          # 0 = permanent, >0 = seconds
    created: int = field(default_factory=lambda: int(time.time()))
    touched: int = field(default_factory=lambda: int(time.time()))
    visible: bool = True
    data_objects: Dict[str, bytes] = field(default_factory=dict)

    @property
    def full_path(self) -> str:
        if self.path == "/":
            return "/" + self.name if self.name else "/"
        return f"{self.path.rstrip('/')}/{self.name}"

    def is_expired(self, now: int) -> bool:
        return self.lifespan > 0 and (self.touched + self.lifespan) < now


class DirectoryTree:
    """In-memory WON2 directory tree with automatic TTL expiration."""

    def __init__(
        self,
        public_ip: str,
        auth_port: int,
        dbproxy_port: int,
        routing_port: int,
        valid_versions: List[str],
    ) -> None:
        self.dirs: Dict[str, DirEntity] = {}
        self.services: Dict[Tuple[str, str, bytes], DirEntity] = {}
        self._seed_defaults(public_ip, auth_port, dbproxy_port, routing_port, valid_versions)

    def _seed_defaults(
        self,
        public_ip: str,
        auth_port: int,
        dbproxy_port: int,
        routing_port: int,
        valid_versions: List[str],
    ) -> None:
        for dpath in (
            "/",
            "/TitanServers",
            "/TitanServers/Auth",
            "/TitanServers/DBProxy",
            "/NR2003",
            "/NR2003/Patch",
            "/NR2003/Chat",
            "/NR2003/Races",
        ):
            self.ensure_directory(dpath)

        # AuthServer under /TitanServers/Auth
        self.add_service(
            DirEntity(
                is_service=True,
                path="/TitanServers/Auth",
                name="AuthServer",
                display_name="OpenNR2003 Auth Server",
                net_addr=pack_net_address(public_ip, auth_port),
                lifespan=0,
            )
        )

        # DBProxyServer entries under /TitanServers/DBProxy (Rankings Server + UserID Server)
        for dname in ("Rankings Server", "UserID Server"):
            self.add_service(
                DirEntity(
                    is_service=True,
                    path="/TitanServers/DBProxy",
                    name="DBProxyServer",
                    display_name=dname,
                    net_addr=pack_net_address(public_ip, dbproxy_port),
                    lifespan=0,
                )
            )

        # TitanRoutingServerG2 under /NR2003 and /NR2003/Chat
        for rpath in ("/NR2003", "/NR2003/Chat"):
            self.add_service(
                DirEntity(
                    is_service=True,
                    path=rpath,
                    name="TitanRoutingServerG2",
                    display_name="OpenNR2003 Lobby",
                    net_addr=pack_net_address(public_ip, routing_port),
                    lifespan=0,
                )
            )

        # Valid versions under /NR2003/Patch (for CheckValidVersionOp)
        patch_dir = self.dirs["/NR2003/Patch"]
        ver_str = "\t".join(valid_versions) if valid_versions else "1.2.0.1"
        patch_dir.data_objects["__ValidVersions"] = ver_str.encode("latin-1")
        patch_dir.data_objects["ValidVersions"] = ver_str.encode("latin-1")
        for ver in valid_versions:
            self.add_service(
                DirEntity(
                    is_service=True,
                    path="/NR2003/Patch",
                    name=ver,
                    display_name=ver,
                    net_addr=b"",
                    lifespan=0,
                    data_objects={"__ValidVersions": ver.encode("latin-1")},
                )
            )

    @staticmethod
    def normalize_path(path: str) -> str:
        p = path.strip().replace("\\", "/")
        if not p.startswith("/"):
            p = "/" + p
        if len(p) > 1 and p.endswith("/"):
            p = p.rstrip("/")
        return p

    def ensure_directory(self, full_path: str) -> DirEntity:
        norm = self.normalize_path(full_path)
        if norm in self.dirs:
            return self.dirs[norm]
        if norm == "/":
            ent = DirEntity(is_service=False, path="/", name="", display_name="/", lifespan=0)
            self.dirs["/"] = ent
            return ent
        parent, _, name = norm.rpartition("/")
        parent = parent if parent else "/"
        if parent not in self.dirs:
            self.ensure_directory(parent)
        ent = DirEntity(is_service=False, path=parent, name=name, display_name=name, lifespan=0)
        self.dirs[norm] = ent
        return ent

    def add_service(self, ent: DirEntity) -> None:
        ent.path = self.normalize_path(ent.path)
        self.ensure_directory(ent.path)
        key = (ent.path.lower(), ent.name.lower(), ent.net_addr)
        ent.touched = int(time.time())
        self.services[key] = ent

    def remove_service(self, path: str, name: str, net_addr: bytes) -> bool:
        norm = self.normalize_path(path)
        key = (norm.lower(), name.lower(), net_addr)
        if key in self.services:
            del self.services[key]
            return True
        # Fallback match by path + name if net_addr omitted
        for k in list(self.services.keys()):
            if k[0] == norm.lower() and k[1] == name.lower() and (not net_addr or k[2] == net_addr):
                del self.services[k]
                return True
        return False

    def renew_service(self, path: str, name: str, net_addr: bytes, lifespan: int) -> bool:
        norm = self.normalize_path(path)
        key = (norm.lower(), name.lower(), net_addr)
        ent = self.services.get(key)
        if ent is None:
            return False
        ent.touched = int(time.time())
        if lifespan > 0:
            ent.lifespan = lifespan
        return True

    def prune_expired(self) -> int:
        now = int(time.time())
        expired_keys = [k for k, v in self.services.items() if v.is_expired(now)]
        for k in expired_keys:
            del self.services[k]
        return len(expired_keys)

    def query(self, path: str, flags: int) -> List[DirEntity]:
        self.prune_expired()
        norm = self.normalize_path(path)
        norm_low = norm.lower()
        recursive = bool(flags & DIR_GF_DECOMPRECURSIVE)
        want_dirs = bool(flags & (DIR_GF_DECOMPROOT | DIR_GF_DECOMPRECURSIVE)) or not (
            flags & DIR_GF_DECOMPSERVICES
        )
        want_svcs = bool(flags & DIR_GF_DECOMPSERVICES) or (flags & 0x7) == 0

        results: List[DirEntity] = []
        # Match directory itself if root requested and not decomposing children only
        if (flags & DIR_GF_DECOMPROOT) and not (flags & DIR_GF_DECOMPSERVICES):
            for dpath, dent in self.dirs.items():
                if dpath.lower() == norm_low:
                    results.append(dent)

        if want_dirs:
            for dpath, dent in self.dirs.items():
                if dpath == "/":
                    continue
                if dent.path.lower() == norm_low:
                    if dent not in results:
                        results.append(dent)
                elif recursive and dent.path.lower().startswith(norm_low.rstrip("/") + "/"):
                    if dent not in results:
                        results.append(dent)

        if want_svcs:
            for ent in self.services.values():
                if ent.path.lower() == norm_low:
                    results.append(ent)
                elif recursive and ent.path.lower().startswith(norm_low.rstrip("/") + "/"):
                    results.append(ent)

        return results

    def list_game_servers(self) -> List[dict]:
        """Return currently registered dynamic race servers for status API."""
        self.prune_expired()
        out = []
        for ent in self.services.values():
            if ent.lifespan > 0 or ent.path.lower().startswith("/nr2003/races"):
                ip, port = unpack_net_address(ent.net_addr)
                out.append(
                    {
                        "path": ent.path,
                        "name": ent.name,
                        "display_name": ent.display_name,
                        "ip": ip,
                        "port": port,
                        "lifespan": ent.lifespan,
                        "touched": ent.touched,
                        "data_keys": sorted(ent.data_objects.keys()),
                    }
                )
        return out


class DirServer:
    """Async TCP WON2 Directory Server (default port 15101)."""

    def __init__(
        self,
        host: str,
        port: int,
        tree: DirectoryTree,
        peer_auth: PeerAuthResponder,
    ) -> None:
        self.host = host
        self.port = port
        self.tree = tree
        self.peer_auth = peer_auth
        self._server: Optional[asyncio.AbstractServer] = None

    async def start(self) -> None:
        self._server = await asyncio.start_server(self._handle_client, self.host, self.port)
        log.info("DirServer listening on %s:%d", self.host, self.port)

    async def stop(self) -> None:
        if self._server is not None:
            self._server.close()
            await self._server.wait_closed()
            self._server = None

    async def _handle_client(
        self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter
    ) -> None:
        peer = writer.get_extra_info("peername")
        peer_ip = peer[0] if peer else "127.0.0.1"
        session: Optional[PeerAuthSession] = None
        try:
            while True:
                frame = await read_won_frame(reader, length_field_size=4)
                if frame is None:
                    break
                if not frame:
                    continue

                # Handle PeerAuth handshake (svc 0xCB)
                if self.peer_auth.is_peer_auth_packet(frame):
                    reply, session, _ = self.peer_auth.handle_packet(frame, session)
                    await write_won_frame(writer, reply, length_field_size=4)
                    continue

                # Unwrap encrypted envelope if active
                encrypted = False
                inner = frame
                if frame[0] == HDR_ENCRYPTED_MSG and session and session.blowfish:
                    rb_env = ReadBuffer(frame)
                    _hdr = rb_env.read_byte()
                    _sid = rb_env.read_short()
                    inner = session.blowfish.decrypt_won(rb_env.read_bytes(rb_env.remaining))
                    encrypted = True

                reply = self._dispatch(inner, peer_ip)
                if reply is not None:
                    if encrypted and session and session.blowfish:
                        env = WriteBuffer()
                        env.write_byte(HDR_ENCRYPTED_MSG)
                        env.write_short(session.session_id)
                        env.write_bytes(session.blowfish.encrypt_won(reply))
                        reply = env.to_bytes()
                    await write_won_frame(writer, reply, length_field_size=4)
        except Exception as exc:
            log.debug("DirServer client %s closed: %s", peer, exc)
        finally:
            writer.close()
            try:
                await writer.wait_closed()
            except Exception:
                pass

    def _dispatch(self, payload: bytes, peer_ip: str) -> Optional[bytes]:
        rb = ReadBuffer(payload)
        hdr = rb.read_byte()
        if hdr != HDR_SMALL_MSG:
            return None
        svc = rb.read_short()
        msg = rb.read_short()
        if svc != SVC_DIR_SERVER:
            return None

        if msg == MSG_GET_DIR:
            return self._handle_get_dir(rb)
        if msg in (MSG_ADD_DIR, MSG_ADD_SVC):
            return self._handle_add_entity(rb, is_service=(msg == MSG_ADD_SVC), peer_ip=peer_ip)
        if msg in (MSG_REMOVE_DIR, MSG_REMOVE_SVC):
            return self._handle_remove_entity(rb, is_service=(msg == MSG_REMOVE_SVC))
        if msg in (MSG_RENEW_DIR, MSG_RENEW_SVC):
            return self._handle_renew_entity(rb, is_service=(msg == MSG_RENEW_SVC))
        if msg in (
            MSG_SET_DATA_OBJS_DIR,
            MSG_SET_DATA_OBJS_SVC,
            MSG_MODIFY_DATA_OBJS_DIR,
            MSG_MODIFY_DATA_OBJS_SVC,
        ):
            return self._status_reply(0)

        log.debug("DirServer unhandled msg %#x", msg)
        return self._status_reply(0)

    def _handle_get_dir(self, rb: ReadBuffer) -> bytes:
        flags = rb.read_long()
        _zero = rb.read_short()
        path = rb.read_wstring(2)
        dobj_filter_count = rb.read_short()
        requested_types: Set[str] = set()
        for _ in range(dobj_filter_count):
            requested_types.add(rb.read_ascii(1))

        entities = self.tree.query(path, flags)
        log.debug("GetDir path=%r flags=%#x -> %d entities", path, flags, len(entities))

        # Ensure type byte is written if both dirs & services may appear
        out_flags = flags
        if len(entities) > 0:
            out_flags |= DIR_GF_ADDTYPE

        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_DIR_SERVER)
        wb.write_short(MSG_GET_DIR_REPLY)
        wb.write_signed_short(0)          # status = WS_Success
        wb.write_byte(0x80)               # seq: 0x80 = last (only) packet
        wb.write_long(out_flags)
        wb.write_short(len(entities))

        for ent in entities:
            if out_flags & DIR_GF_ADDTYPE:
                wb.write_byte(0x53 if ent.is_service else 0x44)  # 'S' or 'D'
            if ent.is_service:
                if out_flags & DIR_GF_SERVADDPATH:
                    wb.write_wstring(ent.path, 2)
                if out_flags & DIR_GF_SERVADDNAME:
                    wb.write_wstring(ent.name, 2)
                if out_flags & DIR_GF_SERVADDNETADDR:
                    wb.write_byte_buf(ent.net_addr, 1)
            else:
                if out_flags & DIR_GF_DIRADDPATH:
                    wb.write_wstring(ent.path, 2)
                if out_flags & DIR_GF_DIRADDNAME:
                    wb.write_wstring(ent.name, 2)
                if out_flags & DIR_GF_DIRADDVISIBLE:
                    wb.write_byte(1 if ent.visible else 0)

            if out_flags & DIR_GF_ADDDISPLAYNAME:
                wb.write_wstring(ent.display_name or ent.name, 2)
            if out_flags & DIR_GF_ADDTOUCHED:
                wb.write_long(ent.touched)
            if out_flags & DIR_GF_ADDLIFESPAN:
                wb.write_long(ent.lifespan)
            if out_flags & DIR_GF_ADDCREATED:
                wb.write_long(ent.created)
            if out_flags & DIR_GF_ADDCRC:
                wb.write_long(0)
            if out_flags & DIR_GF_ADDTOUCHIP:
                wb.write_long(0)
                wb.write_long(0)
            if out_flags & DIR_GF_ADDCREATEIP:
                wb.write_long(0)
                wb.write_long(0)
            if out_flags & DIR_GF_ADDDATAOBJECTS:
                items = [
                    (k, v)
                    for k, v in ent.data_objects.items()
                    if not requested_types or k in requested_types
                ]
                wb.write_short(len(items))
                for k, v in items:
                    if out_flags & DIR_GF_ADDDOTYPE:
                        wb.write_ascii(k, 1)
                    if out_flags & DIR_GF_ADDDODATA:
                        wb.write_byte_buf(v, 2)
            if out_flags & DIR_GF_ADDACLS:
                wb.write_short(0)
        return wb.to_bytes()

    def _handle_add_entity(self, rb: ReadBuffer, is_service: bool, peer_ip: str) -> bytes:
        entity_flags = rb.read_byte()
        path = rb.read_wstring(2)
        name = rb.read_wstring(2)
        net_addr = rb.read_byte_buf(1) if is_service else b""
        display_name = rb.read_wstring(2)
        lifespan = rb.read_long()
        dobj_count = rb.read_short()
        data_objects: Dict[str, bytes] = {}
        for _ in range(dobj_count):
            k = rb.read_ascii(1)
            v = rb.read_byte_buf(2)
            data_objects[k] = v

        # NAT reflection: if flags & 0x10 (DIR_UF_SERVRETURNIP), reflect caller's IPv4
        if is_service and (entity_flags & 0x10):
            _, port = unpack_net_address(net_addr) if len(net_addr) >= 6 else (peer_ip, 32766)
            net_addr = pack_net_address(peer_ip, port)

        if is_service:
            ent = DirEntity(
                is_service=True,
                path=path,
                name=name,
                display_name=display_name or name,
                net_addr=net_addr,
                lifespan=lifespan if lifespan > 0 else 300,
                data_objects=data_objects,
            )
            self.tree.add_service(ent)
            log.info("Registered race service %r at %s (%s)", name, path, unpack_net_address(net_addr))
        else:
            full = f"{self.tree.normalize_path(path).rstrip('/')}/{name}"
            dent = self.tree.ensure_directory(full)
            dent.display_name = display_name or name
            dent.data_objects.update(data_objects)

        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_DIR_SERVER)
        wb.write_short(MSG_STATUS_REPLY)
        wb.write_signed_short(0)
        if is_service and (entity_flags & 0x10):
            wb.write_byte_buf(net_addr, 1)
        return wb.to_bytes()

    def _handle_remove_entity(self, rb: ReadBuffer, is_service: bool) -> bytes:
        path = rb.read_wstring(2)
        if is_service:
            name = rb.read_wstring(2)
            net_addr = rb.read_byte_buf(1)
            self.tree.remove_service(path, name, net_addr)
            log.info("Removed service %r from %s", name, path)
        return self._status_reply(0)

    def _handle_renew_entity(self, rb: ReadBuffer, is_service: bool) -> bytes:
        path = rb.read_wstring(2)
        if is_service:
            name = rb.read_wstring(2)
            net_addr = rb.read_byte_buf(1)
            lifespan = rb.read_long() if rb.remaining >= 4 else 300
            self.tree.renew_service(path, name, net_addr, lifespan)
        return self._status_reply(0)

    @staticmethod
    def _status_reply(status: int) -> bytes:
        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_DIR_SERVER)
        wb.write_short(MSG_STATUS_REPLY)
        wb.write_signed_short(status)
        return wb.to_bytes()
