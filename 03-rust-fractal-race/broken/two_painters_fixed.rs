// The fix for two_painters.rs: give each thread its own half.
//
//     rustc --edition 2024 -o target/fixed broken/two_painters_fixed.rs && target/fixed

use std::thread;

fn main() {
    let mut picture = vec![0u8; 1_000_000];

    // One mutable slice becomes two that can't overlap.
    let (top, bottom) = picture.split_at_mut(500_000);

    thread::scope(|s| {
        s.spawn(|| top.fill(1));
        s.spawn(|| bottom.fill(2));
    });

    println!("first pixel {}, last pixel {}", picture[0], picture[999_999]);
}
