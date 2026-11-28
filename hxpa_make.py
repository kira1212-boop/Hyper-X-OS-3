import sys, os, struct, subprocess, tempfile
def make_hxpa(src, out, title="HXPA App"):
    ext = os.path.splitext(src)[1].lower()
    with tempfile.TemporaryDirectory() as d:
        if ext in (".cpp", ".c"):
            lang = 1; obj = d+"/p.o"; binf = d+"/p.bin"
            subprocess.run(["g++", "-m32", "-ffreestanding", "-O2", "-fPIE", "-fno-exceptions", "-fno-rtti", "-c", src, "-o", obj], check=True)
            subprocess.run(["objcopy", "-O", "binary", "-j", ".text", "-j", ".rodata", obj, binf], check=True)
            pay = open(binf, "rb").read()
        elif ext == ".py":
            lang = 3; pay = open(src, "rb").read() + b"\x00"
        else:
            lang = 2; pay = open(src, "rb").read()
        hdr = bytearray(48); hdr[0:4] = b"HXPA"; hdr[4] = lang
        struct.pack_into("<II", hdr, 8, 48, len(pay))
        tb = title.encode("ascii", "ignore")[:31]; hdr[16:16+len(tb)] = tb
        open(out, "wb").write(hdr + pay)
        print("Built:", out)
if __name__ == "__main__":
    if len(sys.argv) >= 3: make_hxpa(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv)>3 else "HXPA App")
    else:
        open("/tmp/t.py", "w").write('print("PYTHON .HXPA OK!")\n')
        make_hxpa("/tmp/t.py", "demo.hxpa", "Python HXPA")
        b = open("demo.hxpa", "rb").read()
        open("usb_share.img", "wb").write(b"HXUSB1.0" + struct.pack("<I", len(b)) + b + b"\x00"*(1048576-12-len(b)))
