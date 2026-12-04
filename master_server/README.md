# OpenNR2003 Master Server

This application runs a standalone WON2 master server for NASCAR Racing 2003 Season. It replaces the original Sierra.com master servers that closed in 2007. It works with the original game executable and with OpenNR2003.

## What the server provides

The server runs five network services in one Python 3 process. It uses only the Python standard library and SQLite.

- DirServer (TCP port 15101): Lists active race servers, chat servers, authentication servers, database proxy servers, and valid game versions.
- AuthServer (TCP port 15200): Handles account creation, login, password updates, and signed WON2 certificates.
- RoutingServerG2 (TCP port 15300): Hosts chat rooms, lobby user lists, and private whispers.
- DBProxyServer (TCP port 15400): Stores and returns driver ratings, skill histories, and race result summaries in SQLite.
- HttpStatusServer (TCP port 8080): Serves `_wonkver.pub`, message of the day files, and a JSON status page at `/api/status`.

## Start the server

You need Python 3.10 or newer on Linux, Windows, or macOS.

1. Open a terminal in the repository root directory.
2. Start the server with the public IPv4 address of your host:

```bash
python -m master_server --public-ip 203.0.113.10 --data-dir ./master_server_data
```

3. Open TCP ports `15101`, `15200`, `15300`, `15400`, and `8080` in your server firewall.
4. Make sure that the server created `master_server_data/_wonkver.pub` on first startup.

The file `_wonkver.pub` contains the public verifier key (the cryptographic key that the game uses to trust server certificates). The original `NR2003.exe` loads `_wonkver.pub` from the game folder without binary changes.

## Connect a game client

Each player must point the game to your server and install `_wonkver.pub`.

1. Download `_wonkver.pub` from `http://<your-server-ip>:8080/_wonkver.pub`.
2. Copy `_wonkver.pub` into the NASCAR Racing 2003 Season installation folder.
3. Add these three lines to the system `hosts` file (`C:\Windows\System32\drivers\etc\hosts` on Windows):

```text
203.0.113.10 nr2003.m1.sierra.com
203.0.113.10 nr2003.m2.sierra.com
203.0.113.10 nr2003.m3.sierra.com
```

4. Start the game and connect to Sierra.com in the Multiplayer menu.

If you run a dedicated race server with `server.exe`, copy `_wonkver.pub` to the race server folder and add the same `hosts` entries on that machine.

## Command line flags

- `--bind`: Local interface address to listen on. The default is `0.0.0.0`.
- `--public-ip`: Public IPv4 address advertised to clients. The default is `127.0.0.1`.
- `--dir-port`: TCP port for DirServer. The default is `15101`.
- `--auth-port`: TCP port for AuthServer. The default is `15200`.
- `--routing-port`: TCP port for RoutingServerG2. The default is `15300`.
- `--dbproxy-port`: TCP port for DBProxyServer. The default is `15400`.
- `--http-port`: TCP port for HttpStatusServer. Set `0` to disable HTTP.
- `--data-dir`: Folder for `master_server.db`, `keys.json`, and `_wonkver.pub`.
- `--valid-versions`: Comma-separated list of allowed game versions. The default is `1.2.0.1`.
- `--no-auto-register`: Reject unknown usernames on login instead of creating accounts automatically.
- `--verbose`: Print protocol debug logs.

## Run tests

Run the automated protocol test suite from the repository root directory:

```bash
python -m unittest master_server.test_master_server -v
```
