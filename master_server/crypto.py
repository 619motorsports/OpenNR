"""WONAPI-compatible cryptography (ElGamal/DSA, ASN.1 DER, MD5-DSA, Blowfish, Certificates).

Matches NR2003.exe WONAPI routines:
  - ElGamal::SetPublicKey (0x006A0A90)
  - ElGamal::EncryptBlock (0x006A1C70) / DecryptBlock (0x006A1E40)
  - ElGamal::Verify over MD5 (0x006A15D0)
  - Blowfish key schedule (0x0069EE00)
  - AuthPubKeyBlock / AuthCertificate (0x0065F690) / Auth2Certificate (0x0065FCF0)
"""

from __future__ import annotations

import hashlib
import secrets
import struct
import time
from dataclasses import dataclass
from typing import Dict, List, Optional, Tuple


# ---------------------------------------------------------------------------
# ASN.1 DER helpers (matching der_read_integer / der_read_length in NR2003)
# ---------------------------------------------------------------------------

def _der_encode_length(n: int) -> bytes:
    if n < 0x80:
        return bytes([n])
    raw = n.to_bytes((n.bit_length() + 7) // 8, "big")
    return bytes([0x80 | len(raw)]) + raw


def _der_read_length(data: bytes, pos: int) -> Tuple[int, int]:
    if pos >= len(data):
        raise ValueError("DER truncated length")
    first = data[pos]
    pos += 1
    if (first & 0x80) == 0:
        return first, pos
    nbytes = first & 0x7F
    if nbytes == 0 or pos + nbytes > len(data):
        raise ValueError("DER invalid length")
    length = int.from_bytes(data[pos : pos + nbytes], "big")
    return length, pos + nbytes


def der_encode_integer(value: int) -> bytes:
    if value < 0:
        raise ValueError("Only non-negative integers supported")
    if value == 0:
        raw = b"\x00"
    else:
        raw = value.to_bytes((value.bit_length() + 7) // 8, "big")
        if raw[0] & 0x80:
            raw = b"\x00" + raw
    return b"\x02" + _der_encode_length(len(raw)) + raw


def der_decode_integer(data: bytes, pos: int) -> Tuple[int, int]:
    if pos >= len(data) or data[pos] != 0x02:
        raise ValueError("DER expected INTEGER tag 0x02")
    length, pos = _der_read_length(data, pos + 1)
    if pos + length > len(data):
        raise ValueError("DER truncated INTEGER")
    val = int.from_bytes(data[pos : pos + length], "big")
    return val, pos + length


def der_encode_sequence(items: List[bytes]) -> bytes:
    body = b"".join(items)
    return b"\x30" + _der_encode_length(len(body)) + body


def der_unwrap_sequence(data: bytes, pos: int = 0) -> Tuple[int, int]:
    if pos < len(data) and data[pos] == 0x30:
        length, body_pos = _der_read_length(data, pos + 1)
        return body_pos, body_pos + length
    return pos, len(data)


# ---------------------------------------------------------------------------
# Primality testing & ElGamal/DSA keypair generation (p = k*q + 1)
# ---------------------------------------------------------------------------

_SMALL_PRIMES = (
    3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233,
    239, 241, 251,
)


def _is_probable_prime(n: int, rounds: int = 24) -> bool:
    if n < 2:
        return False
    if n in (2, 3):
        return True
    if (n & 1) == 0:
        return False
    for p in _SMALL_PRIMES:
        if n == p:
            return True
        if n % p == 0:
            return False
    d = n - 1
    r = 0
    while (d & 1) == 0:
        d >>= 1
        r += 1
    for _ in range(rounds):
        a = secrets.randbelow(n - 3) + 2
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(r - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True


def _random_prime(bits: int) -> int:
    while True:
        cand = secrets.randbits(bits) | (1 << (bits - 1)) | 1
        if _is_probable_prime(cand):
            return cand


@dataclass
class ElGamalKey:
    p: int
    q: int
    g: int
    y: int
    x: Optional[int] = None

    @property
    def key_bytes(self) -> int:
        return self.p.bit_length() // 8

    def public_der(self) -> bytes:
        return der_encode_sequence([
            der_encode_integer(self.p),
            der_encode_integer(self.q),
            der_encode_integer(self.g),
            der_encode_integer(self.y),
        ])

    @classmethod
    def from_public_der(cls, data: bytes) -> "ElGamalKey":
        pos, _ = der_unwrap_sequence(data, 0)
        p, pos = der_decode_integer(data, pos)
        q, pos = der_decode_integer(data, pos)
        g, pos = der_decode_integer(data, pos)
        y, pos = der_decode_integer(data, pos)
        return cls(p=p, q=q, g=g, y=y, x=None)

    def to_dict(self) -> Dict[str, str]:
        d = {
            "p": format(self.p, "x"),
            "q": format(self.q, "x"),
            "g": format(self.g, "x"),
            "y": format(self.y, "x"),
        }
        if self.x is not None:
            d["x"] = format(self.x, "x")
        return d

    @classmethod
    def from_dict(cls, d: Dict[str, str]) -> "ElGamalKey":
        return cls(
            p=int(d["p"], 16),
            q=int(d["q"], 16),
            g=int(d["g"], 16),
            y=int(d["y"], 16),
            x=int(d["x"], 16) if "x" in d and d["x"] is not None else None,
        )

    @classmethod
    def generate(cls, p_bits: int = 512, q_bits: int = 160) -> "ElGamalKey":
        """Generate a DSA/ElGamal subgroup keypair (p = k*q + 1, g^q = 1 mod p)."""
        q = _random_prime(q_bits)
        k_bits = p_bits - q_bits
        while True:
            k = secrets.randbits(k_bits) | (1 << (k_bits - 1))
            if k & 1:
                k += 1
            p = k * q + 1
            if p.bit_length() == p_bits and _is_probable_prime(p):
                break
        exp = (p - 1) // q
        while True:
            h = secrets.randbelow(p - 3) + 2
            g = pow(h, exp, p)
            if g > 1:
                break
        x = secrets.randbelow(q - 2) + 1
        y = pow(g, x, p)
        return cls(p=p, q=q, g=g, y=y, x=x)

    def sign(self, msg: bytes) -> bytes:
        """Sign MD5(msg) using DSA/ElGamal matching elgamal_verify_006a15d0."""
        if self.x is None:
            raise ValueError("Private key required to sign")
        h = int.from_bytes(hashlib.md5(msg).digest(), "big")
        while True:
            k = secrets.randbelow(self.q - 2) + 1
            r = pow(self.g, k, self.p) % self.q
            if r == 0:
                continue
            k_inv = pow(k, -1, self.q)
            s = (k_inv * (h + self.x * r)) % self.q
            if s != 0:
                break
        return der_encode_sequence([der_encode_integer(r), der_encode_integer(s)])

    def verify(self, msg: bytes, sig: bytes) -> bool:
        """Verify DER signature over MD5(msg), matching elgamal_verify_006a15d0."""
        try:
            pos, _ = der_unwrap_sequence(sig, 0)
            r, pos = der_decode_integer(sig, pos)
            s, pos = der_decode_integer(sig, pos)
            if r <= 0 or r >= self.q or s <= 0 or s >= self.q:
                return False
            h = int.from_bytes(hashlib.md5(msg).digest(), "big")
            w = pow(s, -1, self.q)
            u1 = (h * w) % self.q
            u2 = (r * w) % self.q
            v = ((pow(self.g, u1, self.p) * pow(self.y, u2, self.p)) % self.p) % self.q
            return v == r
        except Exception:
            return False

    def encrypt_won(self, plaintext: bytes) -> bytes:
        """WONAPI ElGamal chunk encryption matching 006A0BF0 / 006A1C70."""
        kb = self.key_bytes
        max_chunk = kb - 2
        if max_chunk <= 0:
            raise ValueError("Key too small for WON ElGamal encryption")
        out = bytearray()
        offset = 0
        while offset < len(plaintext) or (len(plaintext) == 0 and offset == 0):
            chunk = plaintext[offset : offset + max_chunk]
            offset += len(chunk)
            # WONAPI padding: [0x00, pad_len, non-zero random pad..., chunk]
            pad_len = max_chunk - len(chunk)
            block = bytearray(kb)
            block[0] = 0x00
            block[1] = pad_len & 0xFF
            for i in range(pad_len):
                block[2 + i] = secrets.randbelow(255) + 1
            block[2 + pad_len : 2 + pad_len + len(chunk)] = chunk
            m = int.from_bytes(block, "big")
            k = secrets.randbelow(self.p - 3) + 2
            a = pow(self.g, k, self.p)
            b = (m * pow(self.y, k, self.p)) % self.p
            out += a.to_bytes(kb, "big")
            out += b.to_bytes(kb, "big")
            if len(plaintext) == 0:
                break
        return bytes(out)

    def decrypt_won(self, ciphertext: bytes) -> bytes:
        """WONAPI ElGamal chunk decryption matching 006A1040 / 006A1E40."""
        if self.x is None:
            raise ValueError("Private key required to decrypt")
        kb = self.key_bytes
        pair_size = kb * 2
        if pair_size == 0 or (len(ciphertext) % pair_size) != 0:
            raise ValueError("Invalid ElGamal ciphertext length")
        out = bytearray()
        for off in range(0, len(ciphertext), pair_size):
            a = int.from_bytes(ciphertext[off : off + kb], "big")
            b = int.from_bytes(ciphertext[off + kb : off + pair_size], "big")
            ax = pow(a, self.x, self.p)
            inv = pow(ax, -1, self.p)
            m = (b * inv) % self.p
            block = m.to_bytes(kb, "big")
            pad_len = block[1]
            chunk = kb - 2 - pad_len
            if chunk < 0:
                raise ValueError("Invalid ElGamal padding")
            out += block[kb - chunk : kb]
        return bytes(out)


# ---------------------------------------------------------------------------
# Blowfish (standard Schneier P/S tables, matching WONAPI 0069EE00)
# ---------------------------------------------------------------------------

_BF_P_INIT = (
    0x243F6A88, 0x85A308D3, 0x13198A2E, 0x03707344, 0xA4093822, 0x299F31D0,
    0x082EFA98, 0xEC4E6C89, 0x452821E6, 0x38D01377, 0xBE5466CF, 0x34E90C6C,
    0xC0AC29B7, 0xC97C50DD, 0x3F84D5B5, 0xB5470917, 0x9216D5D9, 0x8979FB1B,
)

# Generate the 4x256 Blowfish S-boxes from the hex digits of pi (standard FIPS/Schneier)
# using the exact Spigot/BBP-free Chudnovsky-style integer pi computation once at import.
def _compute_pi_hex_words(count: int) -> List[int]:
    # Compute enough bits of pi using Machin's formula: pi/4 = 4*atan(1/5) - atan(1/239)
    # 1042 32-bit words = 33,344 bits (~10,040 decimal digits); use 34,000 bits precision.
    bits = count * 32 + 128
    scale = 1 << bits

    def arccot(x: int) -> int:
        x2 = x * x
        term = scale // x
        total = term
        n = 1
        while term:
            term //= x2
            n += 2
            if (n // 2) & 1:
                total -= term // n
            else:
                total += term // n
        return total

    pi_scaled = 4 * (4 * arccot(5) - arccot(239))
    frac = pi_scaled - (3 << bits)
    words: List[int] = []
    shift = bits - 32
    for _ in range(count):
        words.append((frac >> shift) & 0xFFFFFFFF)
        shift -= 32
    return words


_PI_WORDS = _compute_pi_hex_words(18 + 1024)
assert tuple(_PI_WORDS[:18]) == _BF_P_INIT, "Pi constant mismatch for Blowfish"
_BF_S_INIT = (
    tuple(_PI_WORDS[18:274]),
    tuple(_PI_WORDS[274:530]),
    tuple(_PI_WORDS[530:786]),
    tuple(_PI_WORDS[786:1042]),
)


class Blowfish:
    """Standard Blowfish block cipher matching WONAPI Blowfish (0x0069EE00)."""

    def __init__(self, key: bytes) -> None:
        if not key:
            key = b"\x00"
        self.p = list(_BF_P_INIT)
        self.s = [list(box) for box in _BF_S_INIT]
        klen = len(key)
        j = 0
        for i in range(18):
            data = 0
            for _ in range(4):
                data = ((data << 8) | key[j]) & 0xFFFFFFFF
                j = (j + 1) % klen
            self.p[i] ^= data
        l_val, r_val = 0, 0
        for i in range(0, 18, 2):
            l_val, r_val = self._encrypt_pair(l_val, r_val)
            self.p[i], self.p[i + 1] = l_val, r_val
        for box in range(4):
            for i in range(0, 256, 2):
                l_val, r_val = self._encrypt_pair(l_val, r_val)
                self.s[box][i], self.s[box][i + 1] = l_val, r_val

    def _f(self, x: int) -> int:
        a = (x >> 24) & 0xFF
        b = (x >> 16) & 0xFF
        c = (x >> 8) & 0xFF
        d = x & 0xFF
        y = (self.s[0][a] + self.s[1][b]) & 0xFFFFFFFF
        y ^= self.s[2][c]
        return (y + self.s[3][d]) & 0xFFFFFFFF

    def _encrypt_pair(self, l_val: int, r_val: int) -> Tuple[int, int]:
        for i in range(16):
            l_val ^= self.p[i]
            r_val ^= self._f(l_val)
            l_val, r_val = r_val, l_val
        l_val, r_val = r_val, l_val
        r_val ^= self.p[16]
        l_val ^= self.p[17]
        return l_val, r_val

    def _decrypt_pair(self, l_val: int, r_val: int) -> Tuple[int, int]:
        for i in range(17, 1, -1):
            l_val ^= self.p[i]
            r_val ^= self._f(l_val)
            l_val, r_val = r_val, l_val
        l_val, r_val = r_val, l_val
        r_val ^= self.p[1]
        l_val ^= self.p[0]
        return l_val, r_val

    def encrypt_ecb(self, data: bytes) -> bytes:
        pad = 8 - (len(data) % 8)
        padded = data + bytes([pad] * pad)
        out = bytearray(len(padded))
        for off in range(0, len(padded), 8):
            l_val, r_val = struct.unpack_from(">II", padded, off)
            l_val, r_val = self._encrypt_pair(l_val, r_val)
            struct.pack_into(">II", out, off, l_val, r_val)
        return bytes(out)

    def decrypt_ecb(self, data: bytes) -> bytes:
        if len(data) == 0 or (len(data) % 8) != 0:
            raise ValueError("Invalid Blowfish block length")
        out = bytearray(len(data))
        for off in range(0, len(data), 8):
            l_val, r_val = struct.unpack_from(">II", data, off)
            l_val, r_val = self._decrypt_pair(l_val, r_val)
            struct.pack_into(">II", out, off, l_val, r_val)
        pad = out[-1]
        if 1 <= pad <= 8 and all(b == pad for b in out[-pad:]):
            return bytes(out[:-pad])
        return bytes(out)

    def encrypt_won(self, data: bytes) -> bytes:
        """WONAPI Blowfish packet encryption (random 1-byte padlen + random pad)."""
        rem = (len(data) + 1) % 8
        pad_len = (8 - rem) % 8
        prefix = bytes([pad_len]) + secrets.token_bytes(pad_len)
        buf = prefix + data
        out = bytearray(len(buf))
        for off in range(0, len(buf), 8):
            l_val, r_val = struct.unpack_from(">II", buf, off)
            l_val, r_val = self._encrypt_pair(l_val, r_val)
            struct.pack_into(">II", out, off, l_val, r_val)
        return bytes(out)

    def decrypt_won(self, data: bytes) -> bytes:
        if len(data) == 0 or (len(data) % 8) != 0:
            raise ValueError("Invalid WON Blowfish ciphertext length")
        out = bytearray(len(data))
        for off in range(0, len(data), 8):
            l_val, r_val = struct.unpack_from(">II", data, off)
            l_val, r_val = self._decrypt_pair(l_val, r_val)
            struct.pack_into(">II", out, off, l_val, r_val)
        pad_len = out[0]
        if 1 + pad_len > len(out):
            raise ValueError("Invalid WON Blowfish pad length")
        return bytes(out[1 + pad_len :])


# ---------------------------------------------------------------------------
# WONAPI Certificate & Public Key Block builders
# ---------------------------------------------------------------------------

def build_auth_pub_key_block(
    verifier_key: ElGamalKey,
    signing_keys: List[ElGamalKey],
    block_id: int = 1,
    valid_seconds: int = 86400 * 365,
) -> bytes:
    """Build a WONAPI AuthPubKeyBlock signed by verifier_key (matching _wonkver.pub)."""
    now = int(time.time())
    body = bytearray()
    body += struct.pack("<HII", block_id & 0xFFFF, now - 60, now + valid_seconds)
    body += struct.pack("<H", len(signing_keys))
    for k in signing_keys:
        der = k.public_der()
        body += struct.pack("<H", len(der)) + der
    body_bytes = bytes(body)
    sig = verifier_key.sign(body_bytes)
    return struct.pack("<H", len(body_bytes)) + body_bytes + sig


def build_auth1_certificate(
    signing_key: ElGamalKey,
    subject_pub_key: ElGamalKey,
    user_id: int,
    community_id: int = 0x524E,  # 'NR'
    trust_level: int = 1,
    block_id: int = 1,
    valid_seconds: int = 86400,
) -> bytes:
    """Build WONAPI AuthCertificate (0x0065F690) signed by signing_key."""
    now = int(time.time())
    pub_der = subject_pub_key.public_der()
    body = struct.pack(
        "<HIIIIHH",
        block_id & 0xFFFF,
        now - 60,
        now + valid_seconds,
        user_id & 0xFFFFFFFF,
        community_id & 0xFFFFFFFF,
        trust_level & 0xFFFF,
        len(pub_der) & 0xFFFF,
    ) + pub_der
    sig = signing_key.sign(body)
    return struct.pack("<H", len(body)) + body + sig


def build_auth2_certificate(
    signing_key: ElGamalKey,
    subject_pub_key: ElGamalKey,
    user_id: int,
    username: str,
    communities: Optional[Dict[int, int]] = None,
    block_id: int = 1,
    valid_seconds: int = 86400,
) -> bytes:
    """Build WONAPI Auth2Certificate (0x0065FCF0) signed by signing_key."""
    now = int(time.time())
    if communities is None:
        communities = {1: 1, 0x524E: 1}
    pub_der = subject_pub_key.public_der()
    uname_utf16 = username.encode("utf-16le")

    # Block 0: user_id, pubkey, username (UTF-16LE bytes), community trust map
    b0 = bytearray()
    b0 += struct.pack("<IH", user_id & 0xFFFFFFFF, len(pub_der))
    b0 += pub_der
    b0 += struct.pack("<H", len(uname_utf16)) + uname_utf16
    b0 += struct.pack("<B", len(communities) & 0xFF)
    for cid, trust in communities.items():
        b0 += struct.pack("<IH", cid & 0xFFFFFFFF, trust & 0xFFFF)

    body = bytearray()
    body += struct.pack("<HII", block_id & 0xFFFF, now - 60, now + valid_seconds)
    body += struct.pack("<H", 1)  # num_blocks = 1
    body += struct.pack("<HH", 0, len(b0)) + b0
    body_bytes = bytes(body)
    sig = signing_key.sign(body_bytes)
    return struct.pack("<H", len(body_bytes)) + body_bytes + sig
