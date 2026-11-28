#![no_std]

#[no_mangle]
pub extern "C" fn hb_clean_query(input: *const u8, out: *mut u8, max_len: usize) -> usize {
    if input.is_null() || out.is_null() || max_len == 0 {
        return 0;
    }
    let mut i = 0usize;
    let mut w = 0usize;
    unsafe {
        while w + 1 < max_len {
            let b = *input.add(i);
            if b == 0 {
                break;
            }
            i += 1;
            let ok = b.is_ascii_alphanumeric()
                || b == b' '
                || b == b'.'
                || b == b'/'
                || b == b':'
                || b == b'-'
                || b == b'_'
                || b == b'?'
                || b == b'='
                || b == b'&';
            if ok {
                *out.add(w) = b;
                w += 1;
            }
        }
        *out.add(w) = 0;
    }
    w
}

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
