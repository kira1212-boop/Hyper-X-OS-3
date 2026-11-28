#!/usr/bin/env python3
import sys, os, struct, subprocess, tempfile

def build_hxpa(src_path, out_path, title="HXPA App"):
    ext = os.path.splitext(src_path)[1].lower()
    with tempfile.TemporaryDirectory() as tmp:
        if ext in (".cpp", ".cc", ".c"):
            lang = 1
            obj = os.path.join(tmp, "app.o")
            binf = os.path.join(tmp, "app.bin")
            subprocess.run(["g++", "-m32", "-ffreestanding", "-O2", "-fPIE", "-fno-exceptions", "-fno-rtti", "-c", src_path, "-o", obj], check=True)
            subprocess.run(["objcopy", "-O", "binary", "-j", ".text", "-j", ".rodata", obj, binf], check=True)
            payload = open(binf, "rb").read()
        elif ext == ".java":
            lang = 2
            subprocess.run(["javac", "-d", tmp, src_path], check=True)
            cls_files = [os.path.join(tmp, f) for f in os.listdir(tmp) if f.endswith(".class")]
            payload = open(cls_files[0], "rb").read()
        else:
            raise ValueError("Use .cpp or .java source file")
        hdr = bytearray(48)
        hdr[0:4] = b"HXPA"
        hdr[4] = lang
        struct.pack_into("<II", hdr, 8, 48, len(payload))
        t_bytes = title.encode("ascii", "ignore")[:31]
        hdr[16:16+len(t_bytes)] = t_bytes
        open(out_path, "wb").write(hdr + payload)
        print(f"Built {out_path} ({len(hdr)+len(payload)} bytes, lang={'C++' if lang==1 else 'Java'})")

if __name__ == "__main__":
    if len(sys.argv) >= 3:
        build_hxpa(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else os.path.basename(sys.argv[2]))
    else:
        os.makedirs("tree/ADMIN/home", exist_ok=True)
        with open("/tmp/demo_cpp.cpp", "w") as f:
            f.write('extern "C" void hxpa_main(void (*print_fn)(int,int,const char*,unsigned int)) { print_fn(24, 52, "C++ .HXPA NATIVE APP RUNNING!", 0x004ADE80); }\n')
        build_hxpa("/tmp/demo_cpp.cpp", "tree/ADMIN/home/hello_cpp.hxpa", "Hello C++ HXPA")
        with open("/tmp/DemoJava.java", "w") as f:
            f.write('public class DemoJava { public static void main(String[] args) { System.out.println("Java .HXPA Bytecode Active!"); } }\n')
        try:
            build_hxpa("/tmp/DemoJava.java", "tree/ADMIN/home/hello_java.hxpa", "Hello Java HXPA")
        except Exception as e:
            hdr = bytearray(48); hdr[0:4] = b"HXPA"; hdr[4] = 2; hdr[16:31] = b"Hello Java HXPA"
            msg = b"Java .HXPA Bytecode Active!\x00"
            struct.pack_into("<II", hdr, 8, 48, len(msg))
            open("tree/ADMIN/home/hello_java.hxpa", "wb").write(hdr + msg)
