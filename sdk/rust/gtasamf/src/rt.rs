// The runtime half of the gtasamf crate (hand-written; lib.rs is generated): the allocator, the
// panic handler and log!. Spec 006, research R15.

use core::fmt::{self, Write};

/// A formatting buffer on the stack: log! writes into it and cuts what doesn't fit.
pub struct LineBuf {
    buf: [u8; 512],
    len: usize,
}

impl LineBuf {
    pub const fn new() -> Self {
        LineBuf { buf: [0; 512], len: 0 }
    }
    pub fn as_str(&self) -> &str {
        // only whole UTF-8 sequences are ever copied in
        unsafe { core::str::from_utf8_unchecked(&self.buf[..self.len]) }
    }
}

impl Write for LineBuf {
    fn write_str(&mut self, s: &str) -> fmt::Result {
        let room = self.buf.len() - self.len;
        let mut n = s.len().min(room);
        while n > 0 && !s.is_char_boundary(n) {
            n -= 1;
        }
        self.buf[self.len..self.len + n].copy_from_slice(&s.as_bytes()[..n]);
        self.len += n;
        Ok(())
    }
}

/// `log!(LOG_INFO, "x = {}", x)`: gtasamf's log with Rust formatting (up to 512 bytes a line).
#[macro_export]
macro_rules! log {
    ($level:expr, $($arg:tt)*) => {{
        let mut line = $crate::LineBuf::new();
        let _ = core::fmt::Write::write_fmt(&mut line, format_args!($($arg)*));
        let _ = $crate::log($level, line.as_str());
    }};
}

#[cfg(all(feature = "panic-handler", target_arch = "wasm32"))]
#[panic_handler]
fn panic(info: &core::panic::PanicInfo) -> ! {
    let mut line = LineBuf::new();
    let _ = write!(line, "panic: {}", info);
    let _ = crate::log(crate::LOG_ERROR, line.as_str());
    core::arch::wasm32::unreachable()
}

#[cfg(all(feature = "allocator", target_arch = "wasm32"))]
mod allocator {
    use core::alloc::{GlobalAlloc, Layout};
    use core::arch::wasm32;

    const PAGE: usize = 65536;
    const CLASSES: usize = 13; // 16 B .. 64 KiB, powers of two

    extern "C" {
        static __heap_base: u8;
    }

    struct Heap {
        free: [usize; CLASSES], // free lists: the next block's address in each block's first word
        big: usize,             // freed large blocks: [next, pages]
        bump: usize,
        end: usize,
    }

    static mut HEAP: Heap = Heap { free: [0; CLASSES], big: 0, bump: 0, end: 0 };

    fn class_of(size: usize) -> usize {
        let mut c = 0;
        while (16usize << c) < size {
            c += 1;
        }
        c
    }

    unsafe fn grow(pages: usize) -> usize {
        let old = wasm32::memory_grow(0, pages);
        if old == usize::MAX {
            0
        } else {
            old * PAGE
        }
    }

    unsafe fn carve(h: &mut Heap, size: usize) -> usize {
        if h.end == 0 {
            h.bump = (&__heap_base as *const u8 as usize + 15) & !15;
            h.end = wasm32::memory_size(0) * PAGE;
        }
        let at = (h.bump + size - 1) & !(size - 1); // a block of 2^k is aligned to 2^k
        if at + size > h.end {
            let need = at + size - h.end;
            if grow((need + PAGE - 1) / PAGE) == 0 {
                return 0;
            }
            h.end = wasm32::memory_size(0) * PAGE;
        }
        h.bump = at + size;
        at
    }

    struct Allocator;

    unsafe impl GlobalAlloc for Allocator {
        unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
            let h = &mut *core::ptr::addr_of_mut!(HEAP);
            let size = layout.size().max(layout.align()).max(16);
            let c = class_of(size);
            if c < CLASSES {
                let head = h.free[c];
                if head != 0 {
                    h.free[c] = *(head as *const usize);
                    return head as *mut u8;
                }
                return carve(h, 16 << c) as *mut u8;
            }
            // large: whole pages (page-aligned, so any alignment up to 64 KiB)
            let pages = (size + PAGE - 1) / PAGE;
            let mut prev: *mut usize = core::ptr::addr_of_mut!(h.big);
            let mut cur = h.big;
            while cur != 0 {
                let next = *(cur as *const usize);
                if *((cur + 8) as *const usize) == pages {
                    *prev = next;
                    return cur as *mut u8;
                }
                prev = cur as *mut usize;
                cur = next;
            }
            grow(pages) as *mut u8
        }

        unsafe fn dealloc(&self, ptr: *mut u8, layout: Layout) {
            let h = &mut *core::ptr::addr_of_mut!(HEAP);
            let size = layout.size().max(layout.align()).max(16);
            let c = class_of(size);
            let p = ptr as usize;
            if c < CLASSES {
                *(p as *mut usize) = h.free[c];
                h.free[c] = p;
            } else {
                *(p as *mut usize) = h.big;
                *((p + 8) as *mut usize) = (size + PAGE - 1) / PAGE;
                h.big = p;
            }
        }
    }

    #[global_allocator]
    static ALLOCATOR: Allocator = Allocator;

    /// The host interface's allocation export (contracts/host-interface-v1.md).
    #[no_mangle]
    pub extern "C" fn gtasamf_alloc(len: u32) -> *mut u8 {
        let layout = match Layout::from_size_align(len.max(1) as usize, 16) {
            Ok(l) => l,
            Err(_) => return core::ptr::null_mut(),
        };
        unsafe { ALLOCATOR.alloc(layout) }
    }
}
