//! The race: the same picture in Python, in Rust, and in Rust on every core.

use std::{
    error::Error,
    process::{Command, Stdio},
    time::{Duration, Instant},
};

use crate::fractal::{Point, View};

const PYTHON_SCRIPT: &str = concat!(env!("CARGO_MANIFEST_DIR"), "/python/mandelbrot.py");
const RUST_RUNS: usize = 5;

pub fn run(view: &View) -> Result<(), Box<dyn Error>> {
    if cfg!(debug_assertions) {
        println!("Note: this is an unoptimised build. Use `cargo run --release -- race`.\n");
    }
    println!(
        "Racing a {} x {} picture, up to {} steps a pixel.\n",
        view.width, view.height, view.max_steps
    );

    println!("Python is running (this is the slow one)...");
    let (python_time, python_steps) = run_python(view)?;
    let (one_time, one) = median_time(|| view.compute());
    let (all_time, all) = median_time(|| view.compute_parallel());

    // A race only counts if everyone ran the same course.
    if !one.iter().map(|p| p.steps).eq(python_steps) {
        return Err("Python and Rust computed different pictures".into());
    }
    if one != all {
        return Err("one core and all cores computed different pictures".into());
    }

    let threads = rayon::current_num_threads();
    println!();
    print_result("Python", python_time, python_time);
    print_result("Rust, 1 thread", one_time, python_time);
    print_result(&format!("Rust, {threads} threads"), all_time, python_time);

    let steps: u64 = one.iter().map(|p| u64::from(p.steps)).sum();
    println!(
        "\nAll three agree on every pixel: {:.1} million steps of z = z² + c each.",
        steps as f64 / 1e6
    );
    println!("(Rust times are the middle of {RUST_RUNS} runs; Python ran once.)");
    Ok(())
}

fn print_result(name: &str, time: Duration, baseline: Duration) {
    let speedup = baseline.as_secs_f64() / time.as_secs_f64();
    let dots = ".".repeat(22_usize.saturating_sub(name.len()));
    println!(
        "{name} {dots} {:>8.3} s {speedup:>7.0}x",
        time.as_secs_f64()
    );
}

/// Run the work several times and return the middle time, with the last result.
fn median_time(work: impl Fn() -> Vec<Point>) -> (Duration, Vec<Point>) {
    let mut times = Vec::new();
    let mut result = Vec::new();
    for _ in 0..RUST_RUNS {
        let start = Instant::now();
        result = work();
        times.push(start.elapsed());
    }
    times.sort();
    (times[RUST_RUNS / 2], result)
}

/// Run the Python version. It times its own loop, so starting up Python isn't
/// counted. It prints the seconds on the first line, then one line per row.
fn run_python(view: &View) -> Result<(Duration, Vec<u32>), Box<dyn Error>> {
    let output = Command::new("python3")
        .arg(PYTHON_SCRIPT)
        .args([view.width, view.height].map(|n| n.to_string()))
        .args([view.max_steps.to_string(), "--steps".into()])
        .args([view.center_x, view.center_y, view.pixel_size()].map(|n| n.to_string()))
        .stderr(Stdio::inherit())
        .output()
        .map_err(|e| format!("couldn't start python3: {e}"))?;
    if !output.status.success() {
        return Err("the Python version failed".into());
    }

    let text = String::from_utf8(output.stdout)?;
    let (seconds, steps) = text.split_once('\n').ok_or("Python printed nothing")?;
    let steps = steps
        .split_whitespace()
        .map(str::parse)
        .collect::<Result<_, _>>()?;
    Ok((Duration::from_secs_f64(seconds.parse()?), steps))
}
