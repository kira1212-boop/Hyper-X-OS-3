import os, glob, shutil, struct, xml.etree.ElementTree as ET

hits = glob.glob(os.path.expanduser("~/Digital/Digital.jar")) + glob.glob(os.path.expanduser("~/*/Digital.jar")) + glob.glob(os.path.expanduser("~/*/*/Digital.jar"))
dig_dir = os.path.dirname(hits[0]) if hits else ""

dig_files = sorted(glob.glob(os.path.join(dig_dir, "examples", "**", "*.dig"), recursive=True)) if dig_dir else []
# Prioritize clean combinatorial & ALU circuits first
preferred = ["HalfAdder.dig", "FullAdder.dig", "Adder8bit.dig", "Xor1.dig", "mux.dig", "demux.dig", "Comp.dig", "ALU.dig"]
ordered = [p for name in preferred for p in dig_files if os.path.basename(p) == name] + [p for p in dig_files if os.path.basename(p) not in preferred]

packed = []
for p in ordered[:16]:
    try:
        root = ET.parse(p).getroot()
        elems = []
        for ve in root.findall(".//visualElement"):
            ename = (ve.findtext("elementName") or "Gate")[:15]
            pos = ve.find("pos")
            x = int(pos.attrib.get("x", 0)) if pos is not None else 0
            y = int(pos.attrib.get("y", 0)) if pos is not None else 0
            elems.append((ename, x, y))
        wires = []
        for w in root.findall(".//wire"):
            p1, p2 = w.find("p1"), w.find("p2")
            if p1 is not None and p2 is not None:
                wires.append((int(p1.attrib.get("x", 0)), int(p1.attrib.get("y", 0)), int(p2.attrib.get("x", 0)), int(p2.attrib.get("y", 0))))
        if elems:
            packed.append((os.path.basename(p), elems[:32], wires[:48]))
    except Exception:
        pass

with open("iso/boot/dig_pack.bin", "wb") as f:
    f.write(b"HXD2" + struct.pack("<I", len(packed)))
    for fn, elems, wires in packed:
        f.write(fn.encode("ascii")[:31].ljust(32, b"\x00"))
        f.write(struct.pack("<II", len(elems), len(wires)))
        for ename, x, y in elems:
            f.write(ename.encode("ascii")[:15].ljust(16, b"\x00"))
            f.write(struct.pack("<ii", x, y))
        for x1, y1, x2, y2 in wires:
            f.write(struct.pack("<iiii", x1, y1, x2, y2))

print(f"Packed {len(packed)} real .dig schematics (elements + wires) -> iso/boot/dig_pack.bin!")
