#!/bin/bash
set -e

echo "[1/3] Compiling HyperC compiler..."
gcc -Wall -O2 main/hyperc.c -o bootstrapped/hyperc

echo "[2/3] Building Bootloader & Kernel (.hcd)..."
./bootstrapped/hyperc systemsource/boot.hc bootstrapped/boot.hcd
./bootstrapped/hyperc systemsource/kernel.hc bootstrapped/kernel.hcd

echo "[3/3] Creating Bootable Disk Image..."
cat bootstrapped/boot.hcd bootstrapped/kernel.hcd > bootstrapped/hyperos.img
truncate -s 1440K bootstrapped/hyperos.img

echo "Done! Run: qemu-system-x86_64 -fda bootstrapped/hyperos.img"
