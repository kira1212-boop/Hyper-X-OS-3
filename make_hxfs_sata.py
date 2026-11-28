import os, subprocess, struct

mods = [
    ("hxos3.bin", ""), ("wp1.bmp", "wp1"), ("wp2.bmp", "wp2"),
    ("wp3.bmp", "wp3"), ("wp4.bmp", "wp4"), ("tree_pack.bin", "treepack"),
    ("Digital.jar", "digitaljar"), ("dig_pack.bin", "digpack"),
    ("hyperos.img", "hyperos"), ("memdisk", "memdisk")
]
cur_sec = 2049
entries = []
blobs = bytearray()
for fn, tag in mods:
    p = "iso/boot/" + fn
    if os.path.exists(p):
        data = open(p, "rb").read()
        blks = (len(data) + 511) // 512
        padded = data + b"\x00" * (blks * 512 - len(data))
        entries.append((fn, tag, cur_sec, blks))
        blobs.extend(padded)
        cur_sec += blks

cfg = (
    "insmod all_video\ninsmod gfxterm\n"
    "set gfxmode=1366x768x32,1280x720x32,1920x1080x32,1024x768x32,auto\n"
    "terminal_output gfxterm\nset gfxpayload=keep\n"
)
for fn, tag, sec, blks in entries:
    if fn == "hxos3.bin":
        cfg += f"multiboot2 (hd0){sec}+{blks}\n"
    elif fn not in ("hyperos.img", "memdisk"):
        cfg += f"module2 (hd0){sec}+{blks} {tag}\n"
cfg += "boot\n"
open("build/embed.cfg", "w").write(cfg)

subprocess.run([
    "grub-mkimage", "-O", "i386-pc", "-p", "(hd0)", "-c", "build/embed.cfg",
    "-o", "build/core.img", "biosdisk", "part_msdos", "multiboot2", "normal", "all_video", "gfxterm"
], check=True)
core = open("build/core.img", "rb").read()
boot_img = open("/usr/lib/grub/i386-pc/boot.img", "rb").read()

img = bytearray(cur_sec * 512)
img[0:440] = boot_img[0:440]
img[446:462] = struct.pack("<BBBBBBBBII", 0x80, 0, 2, 0, 0x7F, 254, 255, 255, 2048, cur_sec - 2048)
img[510:512] = b"\x55\xAA"
img[0x5C:0x64] = struct.pack("<Q", 1)
img[512:512+len(core)] = core

sb_off = 2048 * 512
img[sb_off:sb_off+12] = b"HXFS3.0\x00HXFS"
img[sb_off+12:sb_off+16] = struct.pack("<I", len(entries))
img[2049*512 : 2049*512 + len(blobs)] = blobs
open("iso/boot/sata_boot.img", "wb").write(img)
print(f"Whole-system HXFS3 (0x7F) SATA image built: {len(entries)} components, {cur_sec} sectors ({len(img)//1024} KB)")
