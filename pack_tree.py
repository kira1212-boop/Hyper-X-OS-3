import os, struct, glob
from PIL import Image

imgs = sorted(set(
    glob.glob("tree/**/*.jpg", recursive=True) +
    glob.glob("tree/**/*.png", recursive=True) +
    glob.glob("tree/**/*.bmp", recursive=True)
))
wp_list = []
for p in imgs:
    bmp_path = os.path.splitext(p)[0] + ".bmp"
    if not p.lower().endswith(".bmp"):
        Image.open(p).convert("RGB").resize((800, 600)).save(bmp_path, format="BMP")
    fname = os.path.basename(bmp_path)
    if fname not in [x[0] for x in wp_list] and len(wp_list) < 8:
        im = Image.open(bmp_path).convert("RGB").resize((800, 600))
        wp_list.append((fname, im.tobytes()))

entries = []
for base in ["root", "tree"]:
    for dp, dns, fns in os.walk(base):
        rel_dir = "/" + dp.replace("\\", "/")
        for fn in sorted(fns):
            slot = next((idx for idx, w in enumerate(wp_list) if w[0] == fn), -1)
            entries.append((rel_dir, fn, slot))

with open("iso/boot/tree_pack.bin", "wb") as f:
    f.write(b"HXT2" + struct.pack("<II", len(entries), len(wp_list)))
    for d, fn, slot in entries[:64]:
        f.write(d.encode("ascii")[:47].ljust(48, b"\x00"))
        f.write(fn.encode("ascii")[:31].ljust(32, b"\x00"))
        f.write(struct.pack("<i", slot))
    for fname, rgb in wp_list:
        f.write(fname.encode("ascii")[:31].ljust(32, b"\x00"))
        f.write(rgb)

print(f"Packed {len(entries)} files & {len(wp_list)} named wallpapers: {[w[0] for w in wp_list]}")
