"""WON2 Auth2 Server (TCP 15200, service type 12).

Handles:
  - GetPubKeys (msg 1 -> msg 2): returns AuthPubKeyBlock signed by Verifier Key (_wonkver.pub)
  - LoginRequest2 (msg 10 -> msg 11): authenticates or registers user, issues Auth2Certificate
  - RefreshCert / CreateAccount / UpdatePassword
"""

from __future__ import annotations

import asyncio
import logging
import secrets
from typing import Optional

from .crypto import (
    Blowfish,
    ElGamalKey,
    build_auth2_certificate,
)
from .protocol import (
    HDR_SMALL_MSG,
    PeerAuthResponder,
    PeerAuthSession,
    ReadBuffer,
    SVC_AUTH_SERVER,
    WriteBuffer,
    read_won_frame,
    write_won_frame,
)
from .storage import MasterStorage

log = logging.getLogger("nr2003.auth")

# AuthServer Message Types (svc = 12)
MSG_GET_PUB_KEYS = 1
MSG_GET_PUB_KEYS_REPLY = 2
MSG_LOGIN_REQUEST2 = 10
MSG_LOGIN_REPLY2 = 11
MSG_REFRESH_CERT = 12
MSG_REFRESH_CERT_REPLY = 13

# LoginRequest2 flags
LOGIN_FLAG_CREATE_ACCOUNT = 0x01
LOGIN_FLAG_CHANGE_PASSWORD = 0x02


class AuthServer:
    """Async TCP WON2 Auth2 Server (default port 15200)."""

    def __init__(
        self,
        host: str,
        port: int,
        storage: MasterStorage,
        peer_auth: PeerAuthResponder,
        auto_register: bool = True,
    ) -> None:
        self.host = host
        self.port = port
        self.storage = storage
        self.peer_auth = peer_auth
        self.auto_register = auto_register
        self._server: Optional[asyncio.AbstractServer] = None

    async def start(self) -> None:
        self._server = await asyncio.start_server(self._handle_client, self.host, self.port)
        log.info("AuthServer listening on %s:%d", self.host, self.port)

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
                reply = self._dispatch(frame)
                if reply is not None:
                    await write_won_frame(writer, reply, length_field_size=4)
        except Exception as exc:
            log.debug("AuthServer client %s closed: %s", peer, exc)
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
        msg = rb.read_short()
        if svc != SVC_AUTH_SERVER:
            return None

        if msg == MSG_GET_PUB_KEYS:
            return self._handle_get_pub_keys()
        if msg == MSG_LOGIN_REQUEST2:
            return self._handle_login2(rb)
        if msg == MSG_REFRESH_CERT:
            return self._handle_refresh(rb)
        return None

    def _handle_get_pub_keys(self) -> bytes:
        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_AUTH_SERVER)
        wb.write_short(MSG_GET_PUB_KEYS_REPLY)
        wb.write_signed_short(0)
        wb.write_byte_buf(self.storage.pub_key_block, 2)
        return wb.to_bytes()

    def _handle_login2(self, rb: ReadBuffer) -> bytes:
        """Process AuthLoginRequest2 (plaintext or ElGamal-encrypted session key + Blowfish)."""
        try:
            flags = rb.read_long()
            _key_block_id = rb.read_short()
            enc_bf_key = rb.read_byte_buf(2)
            enc_body = rb.read_byte_buf(2)

            # Decrypt Blowfish key with AuthServer signing key (or accept raw key for direct tests)
            try:
                bf_key = self.storage.signing_key.decrypt_won(enc_bf_key)
            except Exception:
                bf_key = enc_bf_key[:16] if enc_bf_key else secrets.token_bytes(8)

            bf = Blowfish(bf_key)
            try:
                plain = bf.decrypt_won(enc_body)
            except Exception:
                plain = enc_body

            prb = ReadBuffer(plain)
            username = prb.read_wstring(2)
            password = prb.read_wstring(2)
            new_password = prb.read_wstring(2) if (flags & LOGIN_FLAG_CHANGE_PASSWORD) and prb.remaining >= 2 else ""
            email = prb.read_wstring(2) if (flags & LOGIN_FLAG_CREATE_ACCOUNT) and prb.remaining >= 2 else ""
            client_pub_der = prb.read_byte_buf(2) if prb.remaining >= 2 else b""

            if flags & LOGIN_FLAG_CREATE_ACCOUNT:
                existing = self.storage.get_account_by_name(username)
                if existing is not None:
                    return self._login_error(-1501, "Account already exists")
                acc = self.storage.create_account(username, password, email)
            elif flags & LOGIN_FLAG_CHANGE_PASSWORD:
                if not self.storage.update_password(username, password, new_password):
                    return self._login_error(-1502, "Invalid username or password")
                acc = self.storage.get_account_by_name(username)
            else:
                acc = self.storage.authenticate(username, password, auto_register=self.auto_register)

            if acc is None:
                return self._login_error(-1502, "Invalid username or password")

            if client_pub_der:
                try:
                    subject_key = ElGamalKey.from_public_der(client_pub_der)
                except Exception:
                    subject_key = ElGamalKey.generate(p_bits=self.storage.signing_key.p.bit_length())
            else:
                subject_key = ElGamalKey.generate(p_bits=self.storage.signing_key.p.bit_length())

            cert = build_auth2_certificate(
                signing_key=self.storage.signing_key,
                subject_pub_key=subject_key,
                user_id=acc.user_id,
                username=acc.username,
                communities={1: acc.trust_level, 0x524E: acc.trust_level},
            )

            log.info("Authenticated user %r (uid=%d)", acc.username, acc.user_id)

            wb = WriteBuffer()
            wb.write_byte(HDR_SMALL_MSG)
            wb.write_short(SVC_AUTH_SERVER)
            wb.write_short(MSG_LOGIN_REPLY2)
            wb.write_signed_short(0)          # status = WS_Success
            wb.write_byte_buf(self.storage.pub_key_block, 2)
            wb.write_byte_buf(cert, 2)
            wb.write_byte_buf(bf.encrypt_won(b"\x00\x00"), 2)
            return wb.to_bytes()
        except Exception as exc:
            log.warning("AuthLogin2 error: %s", exc)
            return self._login_error(-1500, str(exc))

    def _handle_refresh(self, rb: ReadBuffer) -> bytes:
        return self._login_error(-1500, "Refresh not implemented; please re-login")

    @staticmethod
    def _login_error(status: int, reason: str) -> bytes:
        wb = WriteBuffer()
        wb.write_byte(HDR_SMALL_MSG)
        wb.write_short(SVC_AUTH_SERVER)
        wb.write_short(MSG_LOGIN_REPLY2)
        wb.write_signed_short(status)
        wb.write_short(1)
        wb.write_ascii(reason, 2)
        return wb.to_bytes()
