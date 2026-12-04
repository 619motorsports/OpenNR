"""WON2 / Titan wire framing, ReadBuffer/WriteBuffer, and PeerAuth (svc 0xCB)."""

from __future__ import annotations

import asyncio
import secrets
import socket
import struct
from dataclasses import dataclass
from typing import Optional, Tuple

from .crypto import Blowfish, ElGamalKey, build_auth2_certificate


# WON2 Header Types
HDR_SMALL_MSG = 5          # 1-byte hdr_type(5) + uint16 svc + uint16 msg
HDR_ENCRYPTED_MSG = 12     # 1-byte hdr_type(12) + uint16 session_id + Blowfish payload

# WON2 Service Types
SVC_COMMON = 1
SVC_DIR_SERVER = 2
SVC_AUTH_SERVER = 12
SVC_DB_PROXY = 14          # 0x0E
SVC_ROUTING_G2 = 20        # 0x14
SVC_PEER_AUTH = 0xCB       # 203

# PeerAuth Message Types (svc = 0xCB)
MSG_PEER_AUTH_CLIENT_REQ = 0x32
MSG_PEER_AUTH_SERVER_CHALLENGE = 0x33
MSG_PEER_AUTH_CLIENT_RESPONSE = 0x34
MSG_PEER_AUTH_COMPLETE = 0x35


class WriteBuffer:
    """Little-endian WONAPI WriteBuffer helper."""

    def __init__(self) -> None:
        self._buf = bytearray()

    def write_byte(self, val: int) -> None:
        self._buf.append(val & 0xFF)

    def write_short(self, val: int) -> None:
        self._buf += struct.pack("<H", val & 0xFFFF)

    def write_signed_short(self, val: int) -> None:
        self._buf += struct.pack("<h", val)

    def write_long(self, val: int) -> None:
        self._buf += struct.pack("<I", val & 0xFFFFFFFF)

    def write_bytes(self, data: bytes) -> None:
        self._buf += data

    def write_byte_buf(self, data: bytes, len_bytes: int = 2) -> None:
        if len_bytes == 1:
            self.write_byte(len(data))
        elif len_bytes == 2:
            self.write_short(len(data))
        elif len_bytes == 4:
            self.write_long(len(data))
        self._buf += data

    def write_ascii(self, text: str, len_bytes: int = 2) -> None:
        raw = text.encode("latin-1", errors="replace")
        self.write_byte_buf(raw, len_bytes)

    def write_wstring(self, text: str, len_bytes: int = 2) -> None:
        raw = text.encode("utf-16le")
        # WONAPI writes character count (UTF-16 code units), not byte count
        char_count = len(raw) // 2
        if len_bytes == 1:
            self.write_byte(char_count)
        elif len_bytes == 2:
            self.write_short(char_count)
        elif len_bytes == 4:
            self.write_long(char_count)
        self._buf += raw

    def to_bytes(self) -> bytes:
        return bytes(self._buf)


class ReadBuffer:
    """Little-endian WONAPI ReadBuffer helper."""

    def __init__(self, data: bytes) -> None:
        self.data = data
        self.pos = 0

    @property
    def remaining(self) -> int:
        return len(self.data) - self.pos

    def read_byte(self) -> int:
        if self.pos + 1 > len(self.data):
            raise ValueError("ReadBuffer EOF (byte)")
        val = self.data[self.pos]
        self.pos += 1
        return val

    def read_short(self) -> int:
        if self.pos + 2 > len(self.data):
            raise ValueError("ReadBuffer EOF (short)")
        val = struct.unpack_from("<H", self.data, self.pos)[0]
        self.pos += 2
        return val

    def read_signed_short(self) -> int:
        if self.pos + 2 > len(self.data):
            raise ValueError("ReadBuffer EOF (signed short)")
        val = struct.unpack_from("<h", self.data, self.pos)[0]
        self.pos += 2
        return val

    def read_long(self) -> int:
        if self.pos + 4 > len(self.data):
            raise ValueError("ReadBuffer EOF (long)")
        val = struct.unpack_from("<I", self.data, self.pos)[0]
        self.pos += 4
        return val

    def read_bytes(self, n: int) -> bytes:
        if n < 0 or self.pos + n > len(self.data):
            raise ValueError(f"ReadBuffer EOF ({n} bytes)")
        out = self.data[self.pos : self.pos + n]
        self.pos += n
        return out

    def read_byte_buf(self, len_bytes: int = 2) -> bytes:
        if len_bytes == 1:
            n = self.read_byte()
        elif len_bytes == 2:
            n = self.read_short()
        elif len_bytes == 4:
            n = self.read_long()
        else:
            raise ValueError("Invalid len_bytes")
        return self.read_bytes(n)

    def read_ascii(self, len_bytes: int = 2) -> str:
        return self.read_byte_buf(len_bytes).decode("latin-1", errors="replace")

    def read_wstring(self, len_bytes: int = 2) -> str:
        if len_bytes == 1:
            chars = self.read_byte()
        elif len_bytes == 2:
            chars = self.read_short()
        elif len_bytes == 4:
            chars = self.read_long()
        else:
            raise ValueError("Invalid len_bytes")
        return self.read_bytes(chars * 2).decode("utf-16le", errors="replace")


def pack_net_address(ip: str, port: int) -> bytes:
    """WONAPI 6-byte NetAddress: big-endian uint16 port + 4-byte IPv4."""
    return struct.pack(">H", port & 0xFFFF) + socket.inet_aton(ip)


def unpack_net_address(raw: bytes) -> Tuple[str, int]:
    if len(raw) < 6:
        return ("0.0.0.0", 0)
    port = struct.unpack_from(">H", raw, 0)[0]
    ip = socket.inet_ntoa(raw[2:6])
    return (ip, port)


async def read_won_frame(reader: asyncio.StreamReader, length_field_size: int = 4) -> Optional[bytes]:
    """Read one length-prefixed WONAPI TCP frame (length includes prefix bytes)."""
    try:
        hdr = await reader.readexactly(length_field_size)
    except (asyncio.IncompleteReadError, ConnectionResetError, OSError):
        return None
    if length_field_size == 4:
        total = struct.unpack("<I", hdr)[0]
    elif length_field_size == 2:
        total = struct.unpack("<H", hdr)[0]
    else:
        raise ValueError("Unsupported length_field_size")
    if total < length_field_size or total > 4 * 1024 * 1024:
        return None
    payload_len = total - length_field_size
    if payload_len == 0:
        return b""
    try:
        return await reader.readexactly(payload_len)
    except (asyncio.IncompleteReadError, ConnectionResetError, OSError):
        return None


async def write_won_frame(
    writer: asyncio.StreamWriter, payload: bytes, length_field_size: int = 4
) -> None:
    total = len(payload) + length_field_size
    if length_field_size == 4:
        hdr = struct.pack("<I", total)
    elif length_field_size == 2:
        hdr = struct.pack("<H", total)
    else:
        raise ValueError("Unsupported length_field_size")
    writer.write(hdr + payload)
    await writer.drain()


@dataclass
class PeerAuthSession:
    session_id: int
    auth_mode: int
    blowfish: Optional[Blowfish] = None
    client_user_id: int = 0
    client_username: str = ""
    client_secret: bytes = b""
    server_secret: bytes = b""
    encrypted: bool = False


class PeerAuthResponder:
    """Server-side WONAPI PeerAuth (svc 0xCB, msgs 0x32 -> 0x33 -> 0x34 -> 0x35)."""

    def __init__(self, signing_key: ElGamalKey, server_key: ElGamalKey, server_name: str) -> None:
        self.signing_key = signing_key
        self.server_key = server_key
        self.server_cert = build_auth2_certificate(
            signing_key=signing_key,
            subject_pub_key=server_key,
            user_id=1,
            username=server_name,
        )
        self._next_session_id = 1

    def is_peer_auth_packet(self, payload: bytes) -> bool:
        if len(payload) < 8:
            return False
        svc, msg = struct.unpack_from("<II", payload, 0)
        return svc == SVC_PEER_AUTH and msg in (
            MSG_PEER_AUTH_CLIENT_REQ,
            MSG_PEER_AUTH_CLIENT_RESPONSE,
        )

    def handle_packet(
        self, payload: bytes, session: Optional[PeerAuthSession]
    ) -> Tuple[bytes, PeerAuthSession, bool]:
        """Process a PeerAuth packet. Returns (reply_payload, session, completed)."""
        rb = ReadBuffer(payload)
        svc = rb.read_long()
        msg = rb.read_long()
        if svc != SVC_PEER_AUTH:
            raise ValueError("Not a PeerAuth packet")

        if msg == MSG_PEER_AUTH_CLIENT_REQ:
            auth_mode = rb.read_byte()
            channel_mode = rb.read_byte()
            flags = rb.read_short()
            client_cert_bytes = rb.read_byte_buf(2)

            # Generate 8-byte Blowfish session key + random server challenge
            bf_key = secrets.token_bytes(8)
            sid = self._next_session_id
            self._next_session_id = (self._next_session_id % 0xFFFE) + 1

            sess = PeerAuthSession(
                session_id=sid,
                auth_mode=auth_mode,
                blowfish=Blowfish(bf_key),
                server_secret=bf_key,
                encrypted=(auth_mode == 2 or channel_mode != 0),
            )

            # Extract client's ElGamal public key from client_cert if provided
            client_pub = self._extract_cert_pubkey(client_cert_bytes, sess)
            key_blob = struct.pack("<H", len(bf_key)) + bf_key
            if client_pub is not None:
                enc_key = client_pub.encrypt_won(key_blob)
            else:
                enc_key = key_blob

            wb = WriteBuffer()
            wb.write_long(SVC_PEER_AUTH)
            wb.write_long(MSG_PEER_AUTH_SERVER_CHALLENGE)
            wb.write_byte_buf(enc_key, 2)
            wb.write_byte_buf(self.server_cert, 2)
            return wb.to_bytes(), sess, False

        if msg == MSG_PEER_AUTH_CLIENT_RESPONSE:
            if session is None:
                raise ValueError("PeerAuth response without challenge")
            enc_blob = rb.read_byte_buf(2)
            try:
                dec = self.server_key.decrypt_won(enc_blob)
                if len(dec) >= 2:
                    slen = struct.unpack_from("<H", dec, 0)[0]
                    session.client_secret = dec[2 : 2 + slen]
            except Exception:
                session.client_secret = b""

            # Echo client_secret back (encrypted with client pubkey if available, else Blowfish)
            reply_secret = struct.pack("<H", len(session.client_secret)) + session.client_secret
            if session.blowfish is not None:
                enc_reply = session.blowfish.encrypt_won(reply_secret)
            else:
                enc_reply = reply_secret

            wb = WriteBuffer()
            wb.write_long(SVC_PEER_AUTH)
            wb.write_long(MSG_PEER_AUTH_COMPLETE)
            wb.write_signed_short(0)  # status = WS_Success
            wb.write_byte_buf(enc_reply, 2)
            if session.auth_mode == 1:
                wb.write_short(session.session_id)
            return wb.to_bytes(), session, True

        raise ValueError(f"Unexpected PeerAuth msg {msg:#x}")

    @staticmethod
    def _extract_cert_pubkey(cert_bytes: bytes, sess: PeerAuthSession) -> Optional[ElGamalKey]:
        if len(cert_bytes) < 16:
            return None
        try:
            rb = ReadBuffer(cert_bytes)
            body_len = rb.read_short()
            _block_id = rb.read_short()
            _issue = rb.read_long()
            _expire = rb.read_long()
            num_blocks = rb.read_short()
            if num_blocks >= 1 and body_len <= len(cert_bytes):
                btype = rb.read_short()
                _blen = rb.read_short()
                if btype == 0:
                    sess.client_user_id = rb.read_long()
                    key_bytes = rb.read_byte_buf(2)
                    uname_raw = rb.read_byte_buf(2)
                    sess.client_username = uname_raw.decode("utf-16le", errors="ignore")
                    return ElGamalKey.from_public_der(key_bytes)
        except Exception:
            pass
        return None
