# Hyper X OS 3.00 (`HXOS3`)

**Hyper X OS 3.00** is a 32-bit `i686` Ring 0 bare-metal desktop operating system written in **x86 Assembly (NASM)**, **C/C++**, **Rust**, and **HyperC**.

---

## Core Architecture & Kernel
* **32-Bit Protected Mode (`i386` / `i686`, Ring 0):** Boots via GRUB Multiboot (`iso/boot/hxos3.bin`) with direct hardware MMIO/PIO drivers and a 32-bit `XRGB8888` linear VESA framebuffer.
* **Hybrid Kernel Stack:** Combines low-level x86 assembly boot/hardware routines (`hyperc_ring0.s`, `net_hw.s`), C/C++ desktop & windowing (`hx1_0d`), and Rust memory/filesystem safety (`libhb_san.a`, `librust_memfs.a`).
* **Real Intel `e1000` PCI Networking (`net_e1000.c`):** Native PCI bus scan (`8086:100E`), RX/TX descriptor rings, ARP resolution, UDP DNS queries, and TCP/HTTP client stack.

---

## Built-In Applications & Engines
* **ClassiCube (Minecraft Classic 3D Engine):** Full-window software-rendered 3D voxel engine with a 128-tile `16x16` procedural block texture atlas, cooperative single-threaded map generation (`CC_BUILD_COOPTHREADED`), `W/A/S/D/Space` movement, mouse look, and left/right block breaking & placing.
* **Temple Oracle (KJV Bible, GodSpeak F7 & HolyC):** TempleOS-inspired King James Bible reader, `RDTSC` hardware-entropy GodSpeak verse/word oracle, and interactive HolyC `.HC` runner with PC speaker audio.
* **HyperC Studio (`.HC`) & HX-QEMU VM:** Write bare-metal HyperC code (`#bootloader`, `vga;`, `gradient(...)`, `taskbar(...)`, `title(...)`, `beep(...)`), compile to a 512-byte `0x55AA` boot sector in memory, and boot it inside the built-in 16-bit x86 Real Mode emulator (`HX-QEMU`).
* **NetSurf Web Browser (`E1000`):** Live HTTP web browser powered by the native Intel `e1000` TCP/IP driver.
* **Desktop Suite:** Multi-window `hx1_0d` window manager, 4-edge scalable & theme-matched taskbar (`BOTTOM` / `TOP` / `LEFT` / `RIGHT`), categorized Start Menu (`GAMES`, `DEV`, `SYS`, `APPS`), floating **Docky** launcher (`DOCK`), **Do Not Disturb (`DND`)** gaming mode, persistent wallpaper/theme saving, HyperIDE, HyperCC, Retro Arcade, Doom 3D, and Flying Warfare.

---

## Build & Run in QEMU

```bash
./build.sh
```
