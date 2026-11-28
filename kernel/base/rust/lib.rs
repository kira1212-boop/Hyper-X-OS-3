#![no_std]
use core::cell::UnsafeCell;
use core::panic::PanicInfo;

const HEAP_SIZE: usize = 1024 * 1024 * 64;

struct KernelHeap {
    memory: UnsafeCell<[u8; HEAP_SIZE]>,
    offset: UnsafeCell<usize>,
}

unsafe impl Sync for KernelHeap {}

static HEAP: KernelHeap = KernelHeap {
    memory: UnsafeCell::new([0; HEAP_SIZE]),
    offset: UnsafeCell::new(0),
};

#[no_mangle]
pub extern "C" fn rust_mem_init() -> u32 {
    unsafe {
        *HEAP.offset.get() = 0;
    }
    1
}

#[no_mangle]
pub extern "C" fn rust_kmalloc(size: usize) -> *mut u8 {
    unsafe {
        let aligned = (size + 7) & !7;
        let current = *HEAP.offset.get();
        if current + aligned > HEAP_SIZE {
            return core::ptr::null_mut();
        }
        *HEAP.offset.get() = current + aligned;
        (*HEAP.memory.get()).as_mut_ptr().add(current)
    }
}

#[no_mangle]
pub extern "C" fn rust_fs_mount(hxfs_valid: u32) -> u32 {
    if hxfs_valid == 1 { 1 } else { 0 }
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

#[no_mangle]
pub extern "C" fn rust_format_mbr_sector(buf: *mut u8) {
    if buf.is_null() { return; }
    unsafe {
        for i in 0..512 { *buf.add(i) = 0; }
        // Bootable partition 1 at LBA 1 (type 0x83)
        *buf.add(446) = 0x80;
        *buf.add(450) = 0x83;
        *buf.add(454) = 0x01;
        *buf.add(458) = 0x00;
        *buf.add(459) = 0x10;
        // MBR Boot Signature 0x55AA
        *buf.add(510) = 0x55;
        *buf.add(511) = 0xAA;
    }
}

#[no_mangle]
pub extern "C" fn rust_format_hxfs_superblock(buf: *mut u8) {
    if buf.is_null() { return; }
    unsafe {
        for i in 0..512 { *buf.add(i) = 0; }
        let sig = b"HXFS2.0!";
        for i in 0..8 { *buf.add(i) = sig[i]; }
    }
}

extern "C" {
    fn asm_ring0_cpl() -> u32;
    fn asm_ring0_exec_hccp(bc: *const u8, len: u32, out_msg: *mut u8) -> i32;
}

#[no_mangle]
pub extern "C" fn rust_get_ring_level() -> u32 {
    unsafe { asm_ring0_cpl() }
}

fn parse_u32(s: &[u8]) -> (u32, usize) {
    let mut i = 0;
    while i < s.len() && (s[i] == b' ' || s[i] == b'\t') { i += 1; }
    if i + 1 < s.len() && s[i] == b'0' && (s[i + 1] == b'x' || s[i + 1] == b'X') {
        i += 2;
        let mut v = 0u32;
        while i < s.len() {
            let d = match s[i] {
                b'0'..=b'9' => (s[i] - b'0') as u32,
                b'a'..=b'f' => (s[i] - b'a' + 10) as u32,
                b'A'..=b'F' => (s[i] - b'A' + 10) as u32,
                _ => break,
            };
            v = (v << 4) | d;
            i += 1;
        }
        return (v, i);
    }
    let mut v = 0u32;
    while i < s.len() && s[i] >= b'0' && s[i] <= b'9' {
        v = v * 10 + (s[i] - b'0') as u32;
        i += 1;
    }
    (v, i)
}

// Compiles simple .hc source into .hccp (HyperC Compiled Protections) binary
// Header: [0..4]="HCCP", [4]=Ring0Flag(1), [5]=Checksum, [6..8]=PayloadLen
#[no_mangle]
pub extern "C" fn rust_hc_compile(src: *const u8, out_bin: *mut u8) -> i32 {
    if src.is_null() || out_bin.is_null() { return -1; }
    unsafe {
        let mut slen = 0usize;
        while *src.add(slen) != 0 && slen < 512 { slen += 1; }
        let bytes = core::slice::from_raw_parts(src, slen);
        *out_bin.add(0) = b'H'; *out_bin.add(1) = b'C'; *out_bin.add(2) = b'C'; *out_bin.add(3) = b'P';
        *out_bin.add(4) = 0x01; // Ring-0 Protection Flag
        let mut pos = 8usize;
        let mut i = 0usize;
        while i < slen && pos < 110 {
            while i < slen && (bytes[i] == b' ' || bytes[i] == b'\n' || bytes[i] == b'\r' || bytes[i] == b';') { i += 1; }
            if i >= slen { break; }
            if i + 3 <= slen && (bytes[i] | 32) == b's' && (bytes[i+1] | 32) == b'a' && (bytes[i+2] | 32) == b'y' {
                i += 3;
                while i < slen && bytes[i] != b'"' && bytes[i] != b'\n' { i += 1; }
                if i < slen && bytes[i] == b'"' { i += 1; }
                let start = i;
                while i < slen && bytes[i] != b'"' && bytes[i] != b'\n' && bytes[i] != b';' { i += 1; }
                let msg_len = (i - start).min(40);
                *out_bin.add(pos) = 0x01; pos += 1;
                *out_bin.add(pos) = msg_len as u8; pos += 1;
                for k in 0..msg_len { *out_bin.add(pos) = bytes[start + k]; pos += 1; }
                if i < slen && bytes[i] == b'"' { i += 1; }
            } else if i + 4 <= slen && (bytes[i] | 32) == b'p' && (bytes[i+1] | 32) == b'o' && (bytes[i+2] | 32) == b'r' && (bytes[i+3] | 32) == b't' {
                i += 4;
                let (port, n1) = parse_u32(&bytes[i..]); i += n1;
                let (val, n2) = parse_u32(&bytes[i..]); i += n2;
                *out_bin.add(pos) = 0x02; pos += 1;
                *out_bin.add(pos) = (port & 0xFF) as u8; pos += 1;
                *out_bin.add(pos) = ((port >> 8) & 0xFF) as u8; pos += 1;
                *out_bin.add(pos) = (val & 0xFF) as u8; pos += 1;
            } else if i + 4 <= slen && (bytes[i] | 32) == b'b' && (bytes[i+1] | 32) == b'e' && (bytes[i+2] | 32) == b'e' && (bytes[i+3] | 32) == b'p' {
                i += 4;
                let (freq, n1) = parse_u32(&bytes[i..]); i += n1;
                let div = if freq > 20 { 1193180 / freq } else { 2711 };
                *out_bin.add(pos) = 0x03; pos += 1;
                *out_bin.add(pos) = (div & 0xFF) as u8; pos += 1;
                *out_bin.add(pos) = ((div >> 8) & 0xFF) as u8; pos += 1;
            } else {
                while i < slen && bytes[i] != b'\n' && bytes[i] != b';' { i += 1; }
            }
        }
        *out_bin.add(pos) = 0xFF; pos += 1;
        let plen = (pos - 8) as u16;
        *out_bin.add(6) = (plen & 0xFF) as u8;
        *out_bin.add(7) = ((plen >> 8) & 0xFF) as u8;
        let mut csum = 0u8;
        for k in 8..pos { csum ^= *out_bin.add(k); }
        *out_bin.add(5) = csum;
        *out_bin.add(pos) = 0;
        pos as i32
    }
}

#[no_mangle]
pub extern "C" fn rust_hc_run(bin_buf: *const u8, out_msg: *mut u8) -> i32 {
    if bin_buf.is_null() || out_msg.is_null() { return -1; }
    unsafe {
        if *bin_buf.add(0) != b'H' || *bin_buf.add(1) != b'C' || *bin_buf.add(2) != b'C' || *bin_buf.add(3) != b'P' {
            return -2; // Invalid HCCP protection signature
        }
        let plen = (*bin_buf.add(6) as u32) | ((*bin_buf.add(7) as u32) << 8);
        let mut csum = 0u8;
        for k in 0..plen as usize { csum ^= *bin_buf.add(8 + k); }
        if csum != *bin_buf.add(5) { return -3; } // Checksum tampered
        *out_msg.add(0) = b'R'; *out_msg.add(1) = b'0'; *out_msg.add(2) = b':'; *out_msg.add(3) = b' '; *out_msg.add(4) = 0;
        asm_ring0_exec_hccp(bin_buf.add(8), plen, out_msg.add(4))
    }
}

#[no_mangle]
pub extern "C" fn rust_eh_personality() {}

#[no_mangle]
pub unsafe extern "C" fn memcmp(s1: *const u8, s2: *const u8, n: usize) -> i32 {
    for i in 0..n {
        let a = *s1.add(i);
        let b = *s2.add(i);
        if a != b { return a as i32 - b as i32; }
    }
    0
}

#[no_mangle]
pub unsafe extern "C" fn bcmp(s1: *const u8, s2: *const u8, n: usize) -> i32 {
    memcmp(s1, s2, n)
}
#[no_mangle] pub extern "C" fn rust_hyperc_bootstrap(stage: u32) -> u32 {
    match stage { 0 => 0x48503230, 1 => 0x48504132, 2 => 0x48435032, _ => 0x48435041 }
}
