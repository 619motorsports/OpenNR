"""Main orchestrator and CLI entry point for the OpenNR2003 Master Server."""

from __future__ import annotations

import argparse
import asyncio
import logging
import signal
from dataclasses import dataclass, field
from pathlib import Path
from typing import List, Optional

from .auth_server import AuthServer
from .dbproxy_server import DBProxyServer
from .dir_server import DirServer, DirectoryTree
from .http_status import HttpStatusServer
from .protocol import PeerAuthResponder
from .routing_server import RoutingServer
from .storage import MasterStorage

log = logging.getLogger("nr2003.master")


@dataclass
class MasterServerConfig:
    bind_host: str = "0.0.0.0"
    public_ip: str = "127.0.0.1"
    dir_port: int = 15101
    auth_port: int = 15200
    routing_port: int = 15300
    dbproxy_port: int = 15400
    http_port: int = 8080
    data_dir: Path = field(default_factory=lambda: Path("master_server_data"))
    valid_versions: List[str] = field(default_factory=lambda: ["1.2.0.1"])
    auto_register: bool = True
    key_bits: int = 512
    motd_text: str = "Welcome to the OpenNR2003 Master Server.\n"


class MasterServerApp:
    """Runs all WON2 services (Dir, Auth, Routing, DBProxy, HTTP) in one process."""

    def __init__(self, cfg: MasterServerConfig) -> None:
        self.cfg = cfg
        self.storage = MasterStorage(cfg.data_dir, key_bits=cfg.key_bits)
        self.peer_auth = PeerAuthResponder(
            signing_key=self.storage.signing_key,
            server_key=self.storage.server_key,
            server_name="OpenNR2003Master",
        )
        self.tree = DirectoryTree(
            public_ip=cfg.public_ip,
            auth_port=cfg.auth_port,
            dbproxy_port=cfg.dbproxy_port,
            routing_port=cfg.routing_port,
            valid_versions=cfg.valid_versions,
        )
        self.dir_server = DirServer(cfg.bind_host, cfg.dir_port, self.tree, self.peer_auth)
        self.auth_server = AuthServer(
            cfg.bind_host,
            cfg.auth_port,
            self.storage,
            self.peer_auth,
            auto_register=cfg.auto_register,
        )
        self.routing_server = RoutingServer(cfg.bind_host, cfg.routing_port, self.peer_auth)
        self.dbproxy_server = DBProxyServer(
            cfg.bind_host, cfg.dbproxy_port, self.storage, self.peer_auth
        )
        self.http_server: Optional[HttpStatusServer] = (
            HttpStatusServer(
                cfg.bind_host,
                cfg.http_port,
                self.storage,
                self.tree,
                self.routing_server,
                motd_text=cfg.motd_text,
            )
            if cfg.http_port > 0
            else None
        )

    async def start(self) -> None:
        await self.dir_server.start()
        await self.auth_server.start()
        await self.routing_server.start()
        await self.dbproxy_server.start()
        if self.http_server is not None:
            await self.http_server.start()
        log.info("Verifier public key written to %s", self.storage.verifier_pub_path)

    async def stop(self) -> None:
        if self.http_server is not None:
            await self.http_server.stop()
        await self.dbproxy_server.stop()
        await self.routing_server.stop()
        await self.auth_server.stop()
        await self.dir_server.stop()
        self.storage.close()


def parse_args(argv: Optional[List[str]] = None) -> MasterServerConfig:
    parser = argparse.ArgumentParser(
        description="WON2/Sierra-compatible Master Server for NASCAR Racing 2003 Season"
    )
    parser.add_argument("--bind", default="0.0.0.0", help="Local interface to bind (default: 0.0.0.0)")
    parser.add_argument(
        "--public-ip",
        default="127.0.0.1",
        help="Public IPv4 advertised to NR2003 clients for Auth/DBProxy/Lobby",
    )
    parser.add_argument("--dir-port", type=int, default=15101, help="DirServer TCP port (default: 15101)")
    parser.add_argument("--auth-port", type=int, default=15200, help="AuthServer TCP port (default: 15200)")
    parser.add_argument("--routing-port", type=int, default=15300, help="RoutingServer TCP port (default: 15300)")
    parser.add_argument("--dbproxy-port", type=int, default=15400, help="DBProxyServer TCP port (default: 15400)")
    parser.add_argument("--http-port", type=int, default=8080, help="HTTP status/MOTD port (0 disables)")
    parser.add_argument("--data-dir", type=Path, default=Path("master_server_data"), help="Directory for SQLite DB and keys")
    parser.add_argument(
        "--valid-versions",
        default="1.2.0.1",
        help="Comma-separated list of valid game versions for /NR2003/Patch",
    )
    parser.add_argument(
        "--no-auto-register",
        action="store_true",
        help="Require explicit account creation instead of auto-creating on first login",
    )
    parser.add_argument("--key-bits", type=int, default=512, help="ElGamal key size in bits (default: 512)")
    parser.add_argument("--motd", default="Welcome to the OpenNR2003 Master Server.\n", help="MOTD text")
    parser.add_argument("--verbose", action="store_true", help="Enable debug logging")
    args = parser.parse_args(argv)

    logging.basicConfig(
        level=logging.DEBUG if args.verbose else logging.INFO,
        format="%(asctime)s [%(levelname)s] %(name)s: %(message)s",
    )
    versions = [v.strip() for v in args.valid_versions.split(",") if v.strip()]
    return MasterServerConfig(
        bind_host=args.bind,
        public_ip=args.public_ip,
        dir_port=args.dir_port,
        auth_port=args.auth_port,
        routing_port=args.routing_port,
        dbproxy_port=args.dbproxy_port,
        http_port=args.http_port,
        data_dir=args.data_dir,
        valid_versions=versions or ["1.2.0.1"],
        auto_register=not args.no_auto_register,
        key_bits=args.key_bits,
        motd_text=args.motd,
    )


async def _run_forever(cfg: MasterServerConfig) -> None:
    app = MasterServerApp(cfg)
    await app.start()
    stop_event = asyncio.Event()

    loop = asyncio.get_running_loop()
    for sig_name in ("SIGINT", "SIGTERM"):
        sig = getattr(signal, sig_name, None)
        if sig is not None:
            try:
                loop.add_signal_handler(sig, stop_event.set)
            except NotImplementedError:
                pass

    try:
        await stop_event.wait()
    except (KeyboardInterrupt, asyncio.CancelledError):
        pass
    finally:
        log.info("Shutting down master server...")
        await app.stop()


def main(argv: Optional[List[str]] = None) -> None:
    cfg = parse_args(argv)
    try:
        asyncio.run(_run_forever(cfg))
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
