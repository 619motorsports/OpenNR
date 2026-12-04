"""SQLite persistence for accounts, driver skill histories, and ElGamal keypairs."""

from __future__ import annotations

import hashlib
import json
import os
import secrets
import sqlite3
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Optional, Tuple

from .crypto import ElGamalKey, build_auth_pub_key_block


@dataclass
class Account:
    user_id: int
    username: str
    email: str
    created_at: int
    trust_level: int = 1


@dataclass
class DriverHistory:
    user_id: int
    starts: int = 0
    finishes: int = 0
    laps: int = 0
    incidents: int = 0
    reserved: int = 0
    ratings: Tuple[int, int, int, int] = (5, 5, 5, 5)
    # 4 track types x 9 recent race point slots (int16)
    points: List[List[int]] = None  # type: ignore[assignment]

    def __post_init__(self) -> None:
        if self.points is None:
            self.points = [[0] * 9 for _ in range(4)]


class MasterStorage:
    """Thread-safe SQLite store and persistent WON2 key manager."""

    def __init__(self, data_dir: Path, key_bits: int = 512) -> None:
        self.data_dir = Path(data_dir)
        self.data_dir.mkdir(parents=True, exist_ok=True)
        self.db_path = self.data_dir / "master_server.db"
        self.keys_path = self.data_dir / "keys.json"
        self.verifier_pub_path = self.data_dir / "_wonkver.pub"
        self._key_bits = key_bits

        self.conn = sqlite3.connect(str(self.db_path), check_same_thread=False)
        self.conn.row_factory = sqlite3.Row
        self._init_schema()

        self.verifier_key, self.signing_key, self.server_key = self._load_or_create_keys()
        self.pub_key_block = build_auth_pub_key_block(
            verifier_key=self.verifier_key,
            signing_keys=[self.signing_key],
            block_id=1,
        )

    def close(self) -> None:
        self.conn.close()

    def _init_schema(self) -> None:
        cur = self.conn.cursor()
        cur.executescript(
            """
            CREATE TABLE IF NOT EXISTS accounts (
                user_id       INTEGER PRIMARY KEY AUTOINCREMENT,
                username      TEXT NOT NULL UNIQUE COLLATE NOCASE,
                password_salt TEXT NOT NULL,
                password_hash TEXT NOT NULL,
                email         TEXT NOT NULL DEFAULT '',
                trust_level   INTEGER NOT NULL DEFAULT 1,
                created_at    INTEGER NOT NULL
            );

            CREATE TABLE IF NOT EXISTS driver_skills (
                user_id    INTEGER PRIMARY KEY,
                starts     INTEGER NOT NULL DEFAULT 0,
                finishes   INTEGER NOT NULL DEFAULT 0,
                laps       INTEGER NOT NULL DEFAULT 0,
                incidents  INTEGER NOT NULL DEFAULT 0,
                reserved   INTEGER NOT NULL DEFAULT 0,
                ratings    TEXT NOT NULL DEFAULT '[5,5,5,5]',
                points     TEXT NOT NULL DEFAULT '[[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0]]',
                updated_at INTEGER NOT NULL DEFAULT 0
            );
            """
        )
        # Ensure user_ids start above reserved system IDs (1..99)
        cur.execute("SELECT COUNT(*) AS c FROM accounts")
        if cur.fetchone()["c"] == 0:
            cur.execute(
                "INSERT OR IGNORE INTO sqlite_sequence(name, seq) VALUES ('accounts', 1000)"
            )
        self.conn.commit()

    def _load_or_create_keys(self) -> Tuple[ElGamalKey, ElGamalKey, ElGamalKey]:
        if self.keys_path.exists():
            raw = json.loads(self.keys_path.read_text(encoding="utf-8"))
            vk = ElGamalKey.from_dict(raw["verifier"])
            sk = ElGamalKey.from_dict(raw["signing"])
            svk = ElGamalKey.from_dict(raw["server"])
        else:
            vk = ElGamalKey.generate(p_bits=self._key_bits)
            sk = ElGamalKey.generate(p_bits=self._key_bits)
            svk = ElGamalKey.generate(p_bits=self._key_bits)
            self.keys_path.write_text(
                json.dumps(
                    {
                        "verifier": vk.to_dict(),
                        "signing": sk.to_dict(),
                        "server": svk.to_dict(),
                    },
                    indent=2,
                ),
                encoding="utf-8",
            )
            try:
                os.chmod(self.keys_path, 0o600)
            except OSError:
                pass
        # Always keep _wonkver.pub synced for distribution to NR2003 clients
        self.verifier_pub_path.write_bytes(vk.public_der())
        return vk, sk, svk

    @staticmethod
    def _hash_password(password: str, salt: str) -> str:
        return hashlib.pbkdf2_hmac(
            "sha256", password.encode("utf-8"), salt.encode("ascii"), 100_000
        ).hex()

    # ------------------------------------------------------------------
    # Accounts
    # ------------------------------------------------------------------

    def create_account(self, username: str, password: str, email: str = "") -> Account:
        username = username.strip()
        if not username:
            raise ValueError("Empty username")
        salt = secrets.token_hex(16)
        pw_hash = self._hash_password(password, salt)
        now = int(time.time())
        cur = self.conn.cursor()
        cur.execute(
            """
            INSERT INTO accounts (username, password_salt, password_hash, email, trust_level, created_at)
            VALUES (?, ?, ?, ?, 1, ?)
            """,
            (username, salt, pw_hash, email, now),
        )
        uid = int(cur.lastrowid)
        cur.execute(
            "INSERT OR IGNORE INTO driver_skills (user_id, updated_at) VALUES (?, ?)",
            (uid, now),
        )
        self.conn.commit()
        return Account(user_id=uid, username=username, email=email, created_at=now)

    def get_account_by_name(self, username: str) -> Optional[Account]:
        cur = self.conn.cursor()
        cur.execute(
            "SELECT user_id, username, email, trust_level, created_at FROM accounts WHERE username = ?",
            (username.strip(),),
        )
        row = cur.fetchone()
        if row is None:
            return None
        return Account(
            user_id=row["user_id"],
            username=row["username"],
            email=row["email"],
            trust_level=row["trust_level"],
            created_at=row["created_at"],
        )

    def get_account_by_id(self, user_id: int) -> Optional[Account]:
        cur = self.conn.cursor()
        cur.execute(
            "SELECT user_id, username, email, trust_level, created_at FROM accounts WHERE user_id = ?",
            (user_id,),
        )
        row = cur.fetchone()
        if row is None:
            return None
        return Account(
            user_id=row["user_id"],
            username=row["username"],
            email=row["email"],
            trust_level=row["trust_level"],
            created_at=row["created_at"],
        )

    def authenticate(
        self, username: str, password: str, auto_register: bool = True
    ) -> Optional[Account]:
        username = username.strip()
        if not username:
            return None
        cur = self.conn.cursor()
        cur.execute(
            "SELECT user_id, username, password_salt, password_hash, email, trust_level, created_at "
            "FROM accounts WHERE username = ?",
            (username,),
        )
        row = cur.fetchone()
        if row is None:
            if auto_register:
                return self.create_account(username, password)
            return None
        expected = self._hash_password(password, row["password_salt"])
        if not secrets.compare_digest(expected, row["password_hash"]):
            return None
        return Account(
            user_id=row["user_id"],
            username=row["username"],
            email=row["email"],
            trust_level=row["trust_level"],
            created_at=row["created_at"],
        )

    def update_password(self, username: str, old_password: str, new_password: str) -> bool:
        acc = self.authenticate(username, old_password, auto_register=False)
        if acc is None:
            return False
        salt = secrets.token_hex(16)
        pw_hash = self._hash_password(new_password, salt)
        self.conn.execute(
            "UPDATE accounts SET password_salt = ?, password_hash = ? WHERE user_id = ?",
            (salt, pw_hash, acc.user_id),
        )
        self.conn.commit()
        return True

    def count_accounts(self) -> int:
        row = self.conn.execute("SELECT COUNT(*) AS c FROM accounts").fetchone()
        return int(row["c"]) if row else 0

    # ------------------------------------------------------------------
    # Driver Skill Histories (DBProxy Rankings Server, msgType 0x3ED)
    # ------------------------------------------------------------------

    def get_driver_history(self, user_id: int) -> DriverHistory:
        row = self.conn.execute(
            "SELECT * FROM driver_skills WHERE user_id = ?", (user_id,)
        ).fetchone()
        if row is None:
            return DriverHistory(user_id=user_id)
        ratings_list = json.loads(row["ratings"])
        points_list = json.loads(row["points"])
        return DriverHistory(
            user_id=user_id,
            starts=int(row["starts"]),
            finishes=int(row["finishes"]),
            laps=int(row["laps"]),
            incidents=int(row["incidents"]),
            reserved=int(row["reserved"]),
            ratings=(
                int(ratings_list[0]),
                int(ratings_list[1]),
                int(ratings_list[2]),
                int(ratings_list[3]),
            ),
            points=[[int(v) for v in track[:9]] for track in points_list[:4]],
        )

    def record_race_summary(
        self,
        user_id: int,
        track_type: int,
        finished: int,
        laps: int,
        incidents: int,
        rating: int,
        last_pts: int,
    ) -> None:
        hist = self.get_driver_history(user_id)
        hist.starts += 1
        if finished:
            hist.finishes += 1
        hist.laps += max(0, laps)
        hist.incidents += max(0, incidents)
        t = max(0, min(3, track_type))
        ratings = list(hist.ratings)
        ratings[t] = rating & 0xFF
        pts_row = hist.points[t]
        pts_row = pts_row[1:] + [last_pts & 0xFFFF]
        hist.points[t] = pts_row
        now = int(time.time())
        self.conn.execute(
            """
            INSERT INTO driver_skills (user_id, starts, finishes, laps, incidents, reserved, ratings, points, updated_at)
            VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
            ON CONFLICT(user_id) DO UPDATE SET
                starts = excluded.starts,
                finishes = excluded.finishes,
                laps = excluded.laps,
                incidents = excluded.incidents,
                ratings = excluded.ratings,
                points = excluded.points,
                updated_at = excluded.updated_at
            """,
            (
                user_id,
                hist.starts,
                hist.finishes,
                hist.laps,
                hist.incidents,
                hist.reserved,
                json.dumps(ratings),
                json.dumps(hist.points),
                now,
            ),
        )
        self.conn.commit()
