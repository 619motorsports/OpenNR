"""End-to-end protocol test suite for the OpenNR2003 WON2 Master Server."""

from __future__ import annotations

import asyncio
import json
import secrets
import struct
import tempfile
import unittest
from pathlib import Path

from .auth_server import MSG_GET_PUB_KEYS, MSG_LOGIN_REQUEST2
from .crypto import Blowfish, ElGamalKey
from .dbproxy_server import MSG_TYPE_NR2003_RANKINGS, SUBMSG_GET_HISTORIES, SUBMSG_PUT_SUMMARIES
from .dir_server import (
    DIR_GF_ADDDATAOBJECTS,
    DIR_GF_ADDDISPLAYNAME,
    DIR_GF_ADDDODATA,
    DIR_GF_ADDDOTYPE,
    DIR_GF_ADDTYPE,
    DIR_GF_DECOMPSERVICES,
    DIR_GF_SERVADDNAME,
    DIR_GF_SERVADDNETADDR,
    DIR_GF_SERVADDPATH,
    MSG_ADD_SVC,
    MSG_GET_DIR,
    MSG_GET_DIR_REPLY,
    MSG_REMOVE_SVC,
    MSG_STATUS_REPLY,
)
from .protocol import (
    HDR_SMALL_MSG,
    MSG_PEER_AUTH_CLIENT_REQ,
    MSG_PEER_AUTH_CLIENT_RESPONSE,
    MSG_PEER_AUTH_COMPLETE,
    MSG_PEER_AUTH_SERVER_CHALLENGE,
    ReadBuffer,
    SVC_AUTH_SERVER,
    SVC_DB_PROXY,
    SVC_DIR_SERVER,
    SVC_PEER_AUTH,
    SVC_ROUTING_G2,
    WriteBuffer,
    pack_net_address,
    read_won_frame,
    unpack_net_address,
    write_won_frame,
)
from .routing_server import (
    REVT_CLIENT_JOINED_GROUP,
    REVT_CLIENT_JOINED_SERVER,
    REVT_PEER_CHAT,
    RMSG_JOIN_GROUP,
    RMSG_REGISTER_CLIENT,
    RMSG_SEND_CHAT,
)
from .server import MasterServerApp, MasterServerConfig


class TestMasterServerCrypto(unittest.TestCase):
    def test_elgamal_der_sign_verify_encrypt_decrypt(self) -> None:
        key = ElGamalKey.generate(p_bits=256, q_bits=160)
        pub = ElGamalKey.from_public_der(key.public_der())
        self.assertEqual((pub.p, pub.q, pub.g, pub.y), (key.p, key.q, key.g, key.y))

        msg = b"NR2003 WON2 certificate payload"
        sig = key.sign(msg)
        self.assertTrue(pub.verify(msg, sig))
        self.assertFalse(pub.verify(msg + b"!", sig))

        secret_data = b"session-key-12345678"
        ct = pub.encrypt_won(secret_data)
        pt = key.decrypt_won(ct)
        self.assertEqual(pt, secret_data)

    def test_blowfish_roundtrip(self) -> None:
        bf = Blowfish(b"won2key!")
        for sample in (b"", b"a", b"12345678", b"NASCAR Racing 2003 Season"):
            ct = bf.encrypt_won(sample)
            self.assertEqual(bf.decrypt_won(ct), sample)


class TestMasterServerEndToEnd(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self) -> None:
        self._tmp = tempfile.TemporaryDirectory()
        self.cfg = MasterServerConfig(
            bind_host="127.0.0.1",
            public_ip="127.0.0.1",
            dir_port=25101,
            auth_port=25200,
            routing_port=25300,
            dbproxy_port=25400,
            http_port=25880,
            data_dir=Path(self._tmp.name),
            valid_versions=["1.2.0.1"],
            key_bits=256,
        )
        self.app = MasterServerApp(self.cfg)
        await self.app.start()

    async def asyncTearDown(self) -> None:
        await self.app.stop()
        self._tmp.cleanup()

    async def test_dir_server_discovery_and_race_registration(self) -> None:
        reader, writer = await asyncio.open_connection("127.0.0.1", self.cfg.dir_port)
        try:
            # 1. Query /TitanServers/Auth
            flags = (
                DIR_GF_DECOMPSERVICES
                | DIR_GF_ADDTYPE
                | DIR_GF_SERVADDPATH
                | DIR_GF_SERVADDNAME
                | DIR_GF_SERVADDNETADDR
                | DIR_GF_ADDDISPLAYNAME
            )
            wb = WriteBuffer()
            wb.write_byte(HDR_SMALL_MSG)
            wb.write_short(SVC_DIR_SERVER)
            wb.write_short(MSG_GET_DIR)
            wb.write_long(flags)
            wb.write_short(0)
            wb.write_wstring("/TitanServers/Auth", 2)
            wb.write_short(0)
            await write_won_frame(writer, wb.to_bytes(), 4)

            rep = await read_won_frame(reader, 4)
            assert rep is not None
            rb = ReadBuffer(rep)
            self.assertEqual(rb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(rb.read_short(), SVC_DIR_SERVER)
            self.assertEqual(rb.read_short(), MSG_GET_DIR_REPLY)
            self.assertEqual(rb.read_signed_short(), 0)
            self.assertEqual(rb.read_byte(), 0x80)
            _rflags = rb.read_long()
            count = rb.read_short()
            self.assertEqual(count, 1)
            self.assertEqual(rb.read_byte(), 0x53)
            self.assertEqual(rb.read_wstring(2), "/TitanServers/Auth")
            self.assertEqual(rb.read_wstring(2), "AuthServer")
            ip, port = unpack_net_address(rb.read_byte_buf(1))
            self.assertEqual((ip, port), ("127.0.0.1", self.cfg.auth_port))

            # 2. Register a race server with NAT IP reflection (flags = 0x10)
            add = WriteBuffer()
            add.write_byte(HDR_SMALL_MSG)
            add.write_short(SVC_DIR_SERVER)
            add.write_short(MSG_ADD_SVC)
            add.write_byte(0x10)
            add.write_wstring("/NR2003/Races", 2)
            add.write_wstring("Daytona500", 2)
            add.write_byte_buf(pack_net_address("0.0.0.0", 32766), 1)
            add.write_wstring("Daytona 500 Open", 2)
            add.write_long(300)
            add.write_short(1)
            add.write_ascii("sv_status", 1)
            add.write_byte_buf(b"Daytona", 2)
            await write_won_frame(writer, add.to_bytes(), 4)

            add_rep = await read_won_frame(reader, 4)
            assert add_rep is not None
            arb = ReadBuffer(add_rep)
            self.assertEqual(arb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(arb.read_short(), SVC_DIR_SERVER)
            self.assertEqual(arb.read_short(), MSG_STATUS_REPLY)
            self.assertEqual(arb.read_signed_short(), 0)
            reflected_ip, reflected_port = unpack_net_address(arb.read_byte_buf(1))
            self.assertEqual((reflected_ip, reflected_port), ("127.0.0.1", 32766))
            self.assertEqual(len(self.app.tree.list_game_servers()), 1)

            # 3. Query /NR2003/Patch valid versions
            pwb = WriteBuffer()
            pwb.write_byte(HDR_SMALL_MSG)
            pwb.write_short(SVC_DIR_SERVER)
            pwb.write_short(MSG_GET_DIR)
            pwb.write_long(
                DIR_GF_DECOMPSERVICES
                | DIR_GF_SERVADDNAME
                | DIR_GF_ADDDATAOBJECTS
                | DIR_GF_ADDDOTYPE
                | DIR_GF_ADDDODATA
            )
            pwb.write_short(0)
            pwb.write_wstring("/NR2003/Patch", 2)
            pwb.write_short(0)
            await write_won_frame(writer, pwb.to_bytes(), 4)
            prep = await read_won_frame(reader, 4)
            assert prep is not None
            self.assertIn(b"1.2.0.1", prep)

            # 4. Remove the race server
            rwb = WriteBuffer()
            rwb.write_byte(HDR_SMALL_MSG)
            rwb.write_short(SVC_DIR_SERVER)
            rwb.write_short(MSG_REMOVE_SVC)
            rwb.write_wstring("/NR2003/Races", 2)
            rwb.write_wstring("Daytona500", 2)
            rwb.write_byte_buf(pack_net_address("127.0.0.1", 32766), 1)
            await write_won_frame(writer, rwb.to_bytes(), 4)
            rrep = await read_won_frame(reader, 4)
            assert rrep is not None
            self.assertEqual(len(self.app.tree.list_game_servers()), 0)
        finally:
            writer.close()
            await writer.wait_closed()

    async def test_auth_server_and_peer_auth(self) -> None:
        verifier_pub = ElGamalKey.from_public_der(self.app.storage.verifier_pub_path.read_bytes())

        reader, writer = await asyncio.open_connection("127.0.0.1", self.cfg.auth_port)
        try:
            # 1. GetPubKeys and verify signature against _wonkver.pub
            wb = WriteBuffer()
            wb.write_byte(HDR_SMALL_MSG)
            wb.write_short(SVC_AUTH_SERVER)
            wb.write_short(MSG_GET_PUB_KEYS)
            await write_won_frame(writer, wb.to_bytes(), 4)
            rep = await read_won_frame(reader, 4)
            assert rep is not None
            rb = ReadBuffer(rep)
            self.assertEqual(rb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(rb.read_short(), SVC_AUTH_SERVER)
            self.assertEqual(rb.read_short(), 2)
            self.assertEqual(rb.read_signed_short(), 0)
            pkb = rb.read_byte_buf(2)
            body_len = struct.unpack_from("<H", pkb, 0)[0]
            body = pkb[2 : 2 + body_len]
            sig = pkb[2 + body_len :]
            self.assertTrue(verifier_pub.verify(body, sig))

            # Extract AuthServer signing public key from AuthPubKeyBlock
            brb = ReadBuffer(body)
            _bid = brb.read_short()
            _issue = brb.read_long()
            _exp = brb.read_long()
            kcount = brb.read_short()
            self.assertEqual(kcount, 1)
            auth_pub = ElGamalKey.from_public_der(brb.read_byte_buf(2))

            # 2. Login2 with encrypted session key
            client_key = ElGamalKey.generate(p_bits=256, q_bits=160)
            bf_key = secrets.token_bytes(8)
            bf = Blowfish(bf_key)
            inner = WriteBuffer()
            inner.write_wstring("DaleJr", 2)
            inner.write_wstring("budweiser8", 2)
            inner.write_byte_buf(client_key.public_der(), 2)

            lwb = WriteBuffer()
            lwb.write_byte(HDR_SMALL_MSG)
            lwb.write_short(SVC_AUTH_SERVER)
            lwb.write_short(MSG_LOGIN_REQUEST2)
            lwb.write_long(0)
            lwb.write_short(1)
            lwb.write_byte_buf(auth_pub.encrypt_won(bf_key), 2)
            lwb.write_byte_buf(bf.encrypt_won(inner.to_bytes()), 2)
            await write_won_frame(writer, lwb.to_bytes(), 4)

            lrep = await read_won_frame(reader, 4)
            assert lrep is not None
            lrb = ReadBuffer(lrep)
            self.assertEqual(lrb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(lrb.read_short(), SVC_AUTH_SERVER)
            self.assertEqual(lrb.read_short(), 11)
            self.assertEqual(lrb.read_signed_short(), 0)
            _pkb2 = lrb.read_byte_buf(2)
            cert = lrb.read_byte_buf(2)
            c_body_len = struct.unpack_from("<H", cert, 0)[0]
            self.assertTrue(auth_pub.verify(cert[2 : 2 + c_body_len], cert[2 + c_body_len :]))

            # 3. PeerAuth handshake (svc 0xCB) using issued Auth2Certificate
            p1 = WriteBuffer()
            p1.write_long(SVC_PEER_AUTH)
            p1.write_long(MSG_PEER_AUTH_CLIENT_REQ)
            p1.write_byte(1)  # auth_mode = 1
            p1.write_byte(0)
            p1.write_short(0)
            p1.write_byte_buf(cert, 2)
            await write_won_frame(writer, p1.to_bytes(), 4)

            c1 = await read_won_frame(reader, 4)
            assert c1 is not None
            crb = ReadBuffer(c1)
            self.assertEqual(crb.read_long(), SVC_PEER_AUTH)
            self.assertEqual(crb.read_long(), MSG_PEER_AUTH_SERVER_CHALLENGE)
            enc_sess_key = crb.read_byte_buf(2)
            srv_cert = crb.read_byte_buf(2)
            dec_sess = client_key.decrypt_won(enc_sess_key)
            s_len = struct.unpack_from("<H", dec_sess, 0)[0]
            sess_bf = Blowfish(dec_sess[2 : 2 + s_len])

            # Extract server pubkey and send challenge response
            sc_len = struct.unpack_from("<H", srv_cert, 0)[0]
            self.assertTrue(auth_pub.verify(srv_cert[2 : 2 + sc_len], srv_cert[2 + sc_len :]))
            srb = ReadBuffer(srv_cert[2 : 2 + sc_len])
            _sbid = srb.read_short()
            _si = srb.read_long()
            _se = srb.read_long()
            _snb = srb.read_short()
            _sbt = srb.read_short()
            _sbl = srb.read_short()
            _suid = srb.read_long()
            srv_pub = ElGamalKey.from_public_der(srb.read_byte_buf(2))

            client_secret = b"mysecret"
            p2 = WriteBuffer()
            p2.write_long(SVC_PEER_AUTH)
            p2.write_long(MSG_PEER_AUTH_CLIENT_RESPONSE)
            p2.write_byte_buf(
                srv_pub.encrypt_won(struct.pack("<H", len(client_secret)) + client_secret), 2
            )
            await write_won_frame(writer, p2.to_bytes(), 4)

            c2 = await read_won_frame(reader, 4)
            assert c2 is not None
            c2rb = ReadBuffer(c2)
            self.assertEqual(c2rb.read_long(), SVC_PEER_AUTH)
            self.assertEqual(c2rb.read_long(), MSG_PEER_AUTH_COMPLETE)
            self.assertEqual(c2rb.read_signed_short(), 0)
            echo = sess_bf.decrypt_won(c2rb.read_byte_buf(2))
            self.assertEqual(echo[2:], client_secret)
        finally:
            writer.close()
            await writer.wait_closed()

    async def test_routing_lobby_chat_and_dbproxy_rankings(self) -> None:
        # RoutingServerG2: two clients join Main Lobby and exchange chat
        r1, w1 = await asyncio.open_connection("127.0.0.1", self.cfg.routing_port)
        r2, w2 = await asyncio.open_connection("127.0.0.1", self.cfg.routing_port)
        try:
            for w, name in ((w1, "DriverOne"), (w2, "DriverTwo")):
                reg = WriteBuffer()
                reg.write_byte(HDR_SMALL_MSG)
                reg.write_short(SVC_ROUTING_G2)
                reg.write_short(RMSG_REGISTER_CLIENT)
                reg.write_wstring(name, 2)
                reg.write_wstring("", 2)
                await write_won_frame(w, reg.to_bytes(), 2)

            rep1 = await read_won_frame(r1, 2)
            rep2 = await read_won_frame(r2, 2)
            assert rep1 is not None and rep2 is not None
            # Drain ClientJoinedServer broadcast on r1
            joined_srv = await read_won_frame(r1, 2)
            assert joined_srv is not None
            jrb = ReadBuffer(joined_srv)
            self.assertEqual(jrb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(jrb.read_short(), SVC_ROUTING_G2)
            self.assertEqual(jrb.read_short(), REVT_CLIENT_JOINED_SERVER)

            for r, w in ((r1, w1), (r2, w2)):
                jg = WriteBuffer()
                jg.write_byte(HDR_SMALL_MSG)
                jg.write_short(SVC_ROUTING_G2)
                jg.write_short(RMSG_JOIN_GROUP)
                jg.write_short(1)
                jg.write_wstring("", 2)
                await write_won_frame(w, jg.to_bytes(), 2)
                join_rep = await asyncio.wait_for(read_won_frame(r, 2), timeout=2.0)
                assert join_rep is not None

            # Send chat from client 1 to group 1
            chat = WriteBuffer()
            chat.write_byte(HDR_SMALL_MSG)
            chat.write_short(SVC_ROUTING_G2)
            chat.write_short(RMSG_SEND_CHAT)
            chat.write_short(1)
            chat.write_byte(0)
            chat.write_wstring("Boogity boogity!", 2)
            await write_won_frame(w1, chat.to_bytes(), 2)

            got_chat = False
            for _ in range(6):
                pkt = await asyncio.wait_for(read_won_frame(r2, 2), timeout=2.0)
                assert pkt is not None
                prb = ReadBuffer(pkt)
                if prb.read_byte() == HDR_SMALL_MSG and prb.read_short() == SVC_ROUTING_G2:
                    ev = prb.read_short()
                    if ev == REVT_PEER_CHAT:
                        _sender = prb.read_short()
                        _target = prb.read_short()
                        _flags = prb.read_byte()
                        text = prb.read_wstring(2)
                        self.assertEqual(text, "Boogity boogity!")
                        got_chat = True
                        break
                    self.assertIn(ev, (1, REVT_CLIENT_JOINED_GROUP))
            self.assertTrue(got_chat)
        finally:
            w1.close()
            w2.close()
            await w1.wait_closed()
            await w2.wait_closed()

        # DBProxy: PutSummaries then GetHistories
        dr, dw = await asyncio.open_connection("127.0.0.1", self.cfg.dbproxy_port)
        try:
            put = WriteBuffer()
            put.write_byte(HDR_SMALL_MSG)
            put.write_short(SVC_DB_PROXY)
            put.write_short(MSG_TYPE_NR2003_RANKINGS)
            put.write_short(SUBMSG_PUT_SUMMARIES)
            put.write_byte(1)      # track_type
            put.write_long(42)     # race_id
            put.write_byte(1)      # batch count
            put.write_long(1001)   # driver_id
            put.write_byte(1)      # finished
            put.write_long(50)     # laps
            put.write_long(2)      # incidents
            put.write_byte(8)      # rating
            put.write_short(180)   # last_pts
            await write_won_frame(dw, put.to_bytes(), 4)
            prep = await read_won_frame(dr, 4)
            assert prep is not None

            get = WriteBuffer()
            get.write_byte(HDR_SMALL_MSG)
            get.write_short(SVC_DB_PROXY)
            get.write_short(MSG_TYPE_NR2003_RANKINGS)
            get.write_short(SUBMSG_GET_HISTORIES)
            get.write_byte(1)      # version
            get.write_byte(1)      # count
            get.write_long(1001)   # driver_id
            await write_won_frame(dw, get.to_bytes(), 4)
            grep = await read_won_frame(dr, 4)
            assert grep is not None
            grb = ReadBuffer(grep)
            self.assertEqual(grb.read_byte(), HDR_SMALL_MSG)
            self.assertEqual(grb.read_short(), SVC_DB_PROXY)
            self.assertEqual(grb.read_short(), MSG_TYPE_NR2003_RANKINGS)
            self.assertEqual(grb.read_short(), 2)
            self.assertEqual(grb.read_signed_short(), 0)
            _st = grb.read_ascii(2)
            self.assertEqual(grb.read_byte(), 0x80)
            self.assertEqual(grb.read_byte(), 1)  # has_hist
            self.assertEqual(grb.read_byte(), 1)  # count
            starts = grb.read_long()
            finishes = grb.read_long()
            laps = grb.read_long()
            incidents = grb.read_long()
            _res = grb.read_long()
            ratings = [grb.read_byte() for _ in range(4)]
            self.assertEqual((starts, finishes, laps, incidents), (1, 1, 50, 2))
            self.assertEqual(ratings[1], 8)
        finally:
            dw.close()
            await dw.wait_closed()

    async def test_http_status_and_verifier_download(self) -> None:
        r, w = await asyncio.open_connection("127.0.0.1", self.cfg.http_port)
        try:
            w.write(b"GET /_wonkver.pub HTTP/1.1\r\nHost: localhost\r\n\r\n")
            await w.drain()
            raw = await r.read()
            _, _, body = raw.partition(b"\r\n\r\n")
            self.assertEqual(body, self.app.storage.verifier_key.public_der())
        finally:
            w.close()
            await w.wait_closed()

        r, w = await asyncio.open_connection("127.0.0.1", self.cfg.http_port)
        try:
            w.write(b"GET /api/status HTTP/1.1\r\nHost: localhost\r\n\r\n")
            await w.drain()
            raw = await r.read()
            _, _, body = raw.partition(b"\r\n\r\n")
            data = json.loads(body.decode("utf-8"))
            self.assertEqual(data["service"], "OpenNR2003 Master Server")
        finally:
            w.close()
            await w.wait_closed()


if __name__ == "__main__":
    unittest.main()
