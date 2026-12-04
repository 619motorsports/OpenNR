"""Lightweight async HTTP server for _wonkver.pub, MOTD, and live JSON status."""

from __future__ import annotations

import asyncio
import json
import logging
from typing import Optional

from .dir_server import DirectoryTree
from .routing_server import RoutingServer
from .storage import MasterStorage

log = logging.getLogger("nr2003.http")


class HttpStatusServer:
    """Minimal HTTP/1.1 server with zero external dependencies."""

    def __init__(
        self,
        host: str,
        port: int,
        storage: MasterStorage,
        tree: DirectoryTree,
        routing: RoutingServer,
        motd_text: str = "Welcome to the OpenNR2003 Master Server.\n",
        tou_text: str = "Race clean and respect other drivers.\n",
    ) -> None:
        self.host = host
        self.port = port
        self.storage = storage
        self.tree = tree
        self.routing = routing
        self.motd_text = motd_text
        self.tou_text = tou_text
        self._server: Optional[asyncio.AbstractServer] = None

    async def start(self) -> None:
        self._server = await asyncio.start_server(self._handle_client, self.host, self.port)
        log.info("HttpStatusServer listening on http://%s:%d", self.host, self.port)

    async def stop(self) -> None:
        if self._server is not None:
            self._server.close()
            await self._server.wait_closed()
            self._server = None

    async def _handle_client(
        self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter
    ) -> None:
        try:
            req_line = await asyncio.wait_for(reader.readline(), timeout=5.0)
            if not req_line:
                return
            parts = req_line.decode("latin-1", errors="ignore").strip().split()
            if len(parts) < 2:
                return
            method, target = parts[0].upper(), parts[1].split("?", 1)[0]
            # Drain request headers
            while True:
                line = await asyncio.wait_for(reader.readline(), timeout=5.0)
                if not line or line in (b"\r\n", b"\n"):
                    break

            if method not in ("GET", "HEAD"):
                await self._write_resp(writer, 405, "text/plain", b"Method Not Allowed\n")
                return

            if target == "/_wonkver.pub":
                body = self.storage.verifier_key.public_der()
                await self._write_resp(
                    writer, 200, "application/octet-stream", b"" if method == "HEAD" else body
                )
            elif target in ("/motd/motd.txt", "/motd/sys/motd.txt", "/motd.txt"):
                body = self.motd_text.encode("utf-8")
                await self._write_resp(writer, 200, "text/plain; charset=utf-8", body)
            elif target in ("/motd/tou.txt", "/motd/sys/tou.txt", "/tou.txt"):
                body = self.tou_text.encode("utf-8")
                await self._write_resp(writer, 200, "text/plain; charset=utf-8", body)
            elif target in ("/", "/api/status"):
                payload = {
                    "service": "OpenNR2003 Master Server",
                    "accounts": self.storage.count_accounts(),
                    "race_servers": self.tree.list_game_servers(),
                    "lobby_clients": len(self.routing.clients),
                    "lobby_groups": [
                        {"id": g.group_id, "name": g.name, "members": len(g.members)}
                        for g in self.routing.groups.values()
                    ],
                }
                body = json.dumps(payload, indent=2).encode("utf-8")
                await self._write_resp(writer, 200, "application/json", body)
            else:
                await self._write_resp(writer, 404, "text/plain", b"Not Found\n")
        except Exception:
            pass
        finally:
            writer.close()
            try:
                await writer.wait_closed()
            except Exception:
                pass

    @staticmethod
    async def _write_resp(
        writer: asyncio.StreamWriter, status: int, content_type: str, body: bytes
    ) -> None:
        reason = {200: "OK", 404: "Not Found", 405: "Method Not Allowed"}.get(status, "OK")
        headers = (
            f"HTTP/1.1 {status} {reason}\r\n"
            f"Content-Type: {content_type}\r\n"
            f"Content-Length: {len(body)}\r\n"
            f"Connection: close\r\n\r\n"
        ).encode("ascii")
        writer.write(headers + body)
        await writer.drain()
