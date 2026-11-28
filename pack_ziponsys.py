import sys, struct, os
# Usage: python3 pack_ziponsys.py out.ziponsys /bin/mycc:local_cc
out = sys.argv[1]; entries = []; blobs = bytearray()
header_base = 16 + 40 * (len(sys.argv) - 2)
for spec in sys.argv[2:]:
    vpath, lpath = spec.split(":", 1)
    data = open(lpath, "rb").read()
    entries.append(vpath.encode()[:31].ljust(32, b"\x00") + struct.pack("<II", header_base + len(blobs), len(data)))
    blobs.extend(data)
open(out, "wb").write(b"HXZS\x01\x01" + struct.pack("<HII", len(entries), 0, 0) + b"".join(entries) + blobs)
print("Packed Ring-0 .ziponsys:", out, len(entries), "files")
