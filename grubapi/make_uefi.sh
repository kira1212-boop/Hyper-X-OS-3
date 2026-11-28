#!/bin/bash
set -e

mkdir -p iso/EFI/BOOT iso/boot/grub

if [ -d "grubapi/grub-files/x86_64-efi" ]; then
    grub-mkstandalone \
        --directory="grubapi/grub-files/x86_64-efi" \
        --format=x86_64-efi \
        --output=iso/EFI/BOOT/BOOTX64.EFI \
        --locales="" \
        --fonts="unicode" \
        --modules="part_gpt part_msdos iso9660 fat ext2 normal boot multiboot2 all_video efi_gop efi_uga gfxterm" \
        "boot/grub/grub.cfg=iso/boot/grub/grub.cfg"
fi
