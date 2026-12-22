#!/usr/bin/env python3
"""Makes a stand-in disc and the config that accepts it, to test the game build without any game.

    tools/selftest_disc.py PACKAGE_DIR OUT_DIR

PACKAGE_DIR holds the packaged program; its projectjustice.toml is REPLACED, so use a copy. OUT_DIR gets
selftest.gdi: a GD-ROM layout whose 1ST_READ.BIN is a few SH-4 instructions written here. Then run
    ProjectJusticeRecomp --prepare --data DIR --rom=OUT_DIR/selftest.gdi
which translates, compiles, links and loads a library exactly as it does for the real disc.
"""
import hashlib
import struct
import sys
from pathlib import Path

BASE = 45000  # the high-density area
SECTOR = 2048


def both(n, size):
    return n.to_bytes(size, "little") + n.to_bytes(size, "big")


def record(name, lba, size, is_dir):
    r = bytes([0, 0]) + both(lba, 4) + both(size, 4) + bytes([100, 1, 1, 0, 0, 0, 0, 2 if is_dir else 0, 0, 0])
    r += both(1, 2) + bytes([len(name)]) + name
    r += b"\0" * (len(r) % 2)
    return bytes([len(r)]) + r[1:]


def program():
    """64 functions; each adds its number to r0 and calls the next one, the last returns."""
    out = b""
    for i in range(64):
        code = [0x7000 | i]                                   # add #i,r0
        if i < 63:
            code += [0x4F22, 0xB003, 0x0009, 0x4F26]          # sts.l pr,@-r15; bsr next; nop; lds.l @r15+,pr
            code += [0x000B, 0x0009]                          # rts; nop
        else:
            code += [0x000B, 0x0009]
        out += struct.pack("<%dH" % len(code), *code)
    return out.ljust(4096, b"\0")


def main():
    package, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    boot = program()
    ip = bytearray(16 * SECTOR)
    ip[0:16] = b"SEGA SEGAKATANA "
    ip[0x60:0x70] = b"1ST_READ.BIN    "
    root = record(b"\0", BASE + 18, SECTOR, True) + record(b"\1", BASE + 18, SECTOR, True)
    root += record(b"1ST_READ.BIN;1", BASE + 19, len(boot), False)
    pvd = bytearray(SECTOR)
    pvd[0:7] = b"\x01CD001\x01"
    pvd[80:88] = both(19 + len(boot) // SECTOR, 4)
    pvd[120:124] = pvd[124:128] = both(1, 2)
    pvd[128:132] = both(SECTOR, 2)
    pvd[156:190] = record(b"\0", BASE + 18, SECTOR, True)
    end = b"\xffCD001\x01".ljust(SECTOR, b"\0")
    data = bytes(ip) + bytes(pvd) + end + root.ljust(SECTOR, b"\0") + boot
    (out / "track03.bin").write_bytes(data.ljust(SECTOR * 300, b"\0"))
    (out / "track01.bin").write_bytes(b"\0" * SECTOR * 300)
    (out / "selftest.gdi").write_text(f"2\n1 0 4 {SECTOR} track01.bin 0\n3 {BASE} 4 {SECTOR} track03.bin 0\n")
    config = package / "projectjustice.toml"
    if not config.is_file():
        sys.exit(f"{config}: not a packaged program")
    config.write_text(f"""[game]
id = "projectjustice"
title = "Build test"

[disc]
sha1_1st_read = "{hashlib.sha1(boot).hexdigest()}"
gdrom = true

[binary]
path = "extracted/fs/1ST_READ.BIN"
load_address = 0x8C010000
link_address = 0x0C010000
entry = 0x8C010000
""")
    print(out / "selftest.gdi")


if __name__ == "__main__":
    main()
