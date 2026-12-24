// This program is broken on purpose, and Rust refuses to build it.
//
//     rustc --edition 2024 broken/two_painters.rs
//
// Two threads paint the same picture at the same time. Which colour wins
// depends on luck: that's a data race. Many languages would let you run it.

use std::thread;

fn main() {
    let mut picture = vec![0u8; 1_000_000];

    thread::scope(|s| {
        s.spawn(|| picture.fill(1));
        s.spawn(|| picture.fill(2));
    });

    println!("{:?}", &picture[..10]);
}
