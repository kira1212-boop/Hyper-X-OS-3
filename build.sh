[ -f usb_share.img ] || qemu-img create -f raw usb_share.img 32M
#!/bin/bash
set -e
mkdir -p build iso/boot/grub
python3 -c 'import glob; from PIL import Image
for i, fn in enumerate(sorted(glob.glob("*.jpg") + glob.glob("*.jpeg"))[:4], 1):
    Image.open(fn).convert("RGB").resize((800, 600)).save(f"iso/boot/wp{i}.bmp", format="BMP")
'
python3 pack_tree.py
python3 build_hc_pipeline.py
nasm -f elf32 kernel/base/assembly/boot.s -o build/boot.o
nasm -f elf32 kernel/base/assembly/disk_io.s -o build/disk_io.o
nasm -f elf32 kernel/base/assembly/pit_audio.asm -o build/pit_audio.o
nasm -f elf32 kernel/base/assembly/sata_install.asm -o build/sata_install.o
nasm -f elf32 kernel/base/assembly/hyperc_ring0.s -o build/hyperc_ring0.o
nasm -f elf32 kernel/base/assembly/hyperc_loader.s -o build/hyperc_loader.o
nasm -f elf32 kernel/base/C/hyperc_hw.s -o build/hyperc_hw.o
nasm -f elf32 kernel/base/C/mouse_hw.s -o build/mouse_hw.o
nasm -f elf32 kernel/base/C/keyboard_hw.s -o build/keyboard_hw.o
nasm -f elf32 kernel/base/HXFS/hxfs_sig.s -o build/hxfs_sig.o
nasm -f elf32 kernel/base/C/net_hw.s -o build/net_hw.o
nasm -f elf32 kernel/base/C/ziponsys_bits.s -o build/ziponsys_bits.o
for f in kernel/base/C/*.c; do gcc -m32 -ffreestanding -fno-stack-protector -mno-sse -mno-mmx -O3 -fomit-frame-pointer -finline-functions -march=i686 -c "$f" -o "build/$(basename "${f%.c}.o")"; done
for f in kernel/base/gui/*.cpp kernel/base/software/*.cpp kernel/base/filemaker/*.cpp kernel/base/directorymaker/*.cpp; do
    [ -f "$f" ] && g++ -m32 -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-stack-protector -mno-sse -mno-mmx -O3 -fomit-frame-pointer -finline-functions -march=i686 -c "$f" -o "build/$(basename "${f%.cpp}.o")"
done

rustc --crate-type=staticlib --target=i686-unknown-linux-gnu -C opt-level=2 -C panic=abort kernel/base/rust/hb_sanitizer.rs -o build/libhb_san.a && objcopy --redefine-sym _RNvCs5fGHjzWXRav_7___rustc17rust_begin_unwind=hb_san_panic build/libhb_san.a
CC_FLAGS="-m32 -w -ffreestanding -fno-stack-protector -O2 -march=i686 -DCC_BUILD_MANUAL -DCC_BUILD_CONSOLE -DCC_BUILD_LOWMEM -DCC_BUILD_TINYMEM -DCC_BUILD_NOAUDIO -DCC_BUILD_COOPTHREADED -DCC_NET_BACKEND=CC_NET_BACKEND_BUILTIN -DCC_AUD_BACKEND=CC_AUD_BACKEND_NONE -DCC_GFX_BACKEND=CC_GFX_BACKEND_SOFTGPU -Ithird_party/classicube/src"
gcc $CC_FLAGS -c kernel/base/software/classicube_hxos.c -o build/cc_hxos.o
for f in Animations Audio Audio_Null AxisLinesRenderer Bitmap Block BlockPhysics Builder Camera Chat Commands Deflate Drawer Drawer2D Entity EntityComponents EntityRenderers EnvRenderer Event ExtMath FancyLighting Formats Game GameVersion Generator Graphics_SoftGPU Gui HeldBlockRenderer Http_Worker Input InputHandler Inventory IsometricDrawer Launcher LBackend LScreens LWeb LWidgets Lighting Logger MapRenderer MenuOptions Menus Model Options PackedCol Particle Physics Picking PluginAPI Protocol Queue Resources Screens SelectionBox SelOutlineRenderer Server SSL Stream String SystemFonts TexturePack TouchUI Utils Vectors Vorbis Widgets World; do
    [ -f "build/cc_$f.o" ] || gcc $CC_FLAGS -c "third_party/classicube/src/$f.c" -o "build/cc_$f.o"
done
ld -m elf_i386 -T linker.ld -o iso/boot/hxos3.bin build/*.o build/libhb_san.a build/librust_memfs.a
python3 make_hxfs_sata.py
grub-mkrescue --locales="" --themes="" --fonts="" -o hxos3.iso iso -- -volid HXOS3
[ -f hxos3_disk.img ] || qemu-img create -f raw hxos3_disk.img 4G
KVM_OPT=""; [ -w /dev/kvm ] && KVM_OPT="-enable-kvm -cpu host"; qemu-system-i386 $KVM_OPT -m 512M -serial stdio -boot d -cdrom hxos3.iso -device ahci,id=ahci -drive id=sata0,file=hxos3_disk.img,if=none,format=raw -device ide-hd,drive=sata0,bus=ahci.0 -drive if=none,id=usb0,format=raw,file=usb_share.img -device usb-ehci,id=ehci -device usb-storage,bus=ehci.0,drive=usb0 -vga std -nic user,model=e1000
