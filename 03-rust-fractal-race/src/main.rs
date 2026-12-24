//! Fractal Race: draw the Mandelbrot set, or race Rust against Python at it.

mod fractal;
mod palette;
mod picture;
mod race;

use std::{env, error::Error, path::PathBuf, process::ExitCode, str::FromStr, time::Instant};

use fractal::View;
use palette::{PALETTES, Palette};

/// Beyond this, neighbouring pixels get too close for a 64-bit number to tell
/// apart, and the picture turns to blocks.
const MAX_ZOOM: f64 = 1e13;

/// Good places to look: name, center x, center y, zoom.
const SPOTS: &[(&str, f64, f64, f64)] = &[
    ("full", -0.65, 0.0, 1.0),
    ("seahorse", -0.7490, 0.1127, 180.0),
    ("elephant", 0.2820, 0.0100, 90.0),
    ("spiral", -0.761574, -0.0847596, 1500.0),
    ("mini", -1.7600, 0.0, 45.0),
];

struct Options {
    view: View,
    /// `None` means "work it out from the zoom".
    steps: Option<u32>,
    samples: usize,
    palette: &'static Palette,
    output: PathBuf,
}

fn main() -> ExitCode {
    let args: Vec<String> = env::args().skip(1).collect();
    match run(&args) {
        Ok(()) => ExitCode::SUCCESS,
        Err(error) => {
            eprintln!("error: {error}");
            ExitCode::FAILURE
        }
    }
}

fn run(args: &[String]) -> Result<(), Box<dyn Error>> {
    let wants_help = args.iter().any(|a| a == "--help" || a == "-h");
    match args.split_first() {
        Some((command, rest)) if !wants_help => match command.as_str() {
            "draw" => draw(&parse(rest, (1920, 1080))?),
            "race" => {
                let mut options = parse(rest, (960, 540))?;
                options.view.max_steps = options.steps.unwrap_or(500);
                race::run(&options.view)
            }
            other => Err(format!("unknown command '{other}' (try --help)").into()),
        },
        _ => {
            print_help();
            Ok(())
        }
    }
}

fn draw(options: &Options) -> Result<(), Box<dyn Error>> {
    let view = &options.view;
    if view.zoom > MAX_ZOOM {
        eprintln!("warning: past zoom {MAX_ZOOM:e} the picture turns to blocks");
    }
    let start = Instant::now();
    let rgb = picture::draw(view, options.palette, options.samples);
    let elapsed = start.elapsed();
    picture::save(&options.output, view, &rgb)
        .map_err(|e| format!("couldn't write {}: {e}", options.output.display()))?;
    println!(
        "Drew {} x {} at zoom {}, up to {} steps, in {:.2} s -> {}",
        view.width,
        view.height,
        view.zoom,
        view.max_steps,
        elapsed.as_secs_f64(),
        options.output.display()
    );
    Ok(())
}

fn parse(args: &[String], (width, height): (usize, usize)) -> Result<Options, Box<dyn Error>> {
    let (_, center_x, center_y, zoom) = SPOTS[0];
    let mut options = Options {
        view: View {
            width,
            height,
            center_x,
            center_y,
            zoom,
            max_steps: 0,
        },
        steps: None,
        samples: 2,
        palette: &PALETTES[0],
        output: PathBuf::from("fractal.png"),
    };

    let mut args = args.iter();
    while let Some(flag) = args.next() {
        let mut value = || args.next().ok_or(format!("{flag} needs a value"));
        let view = &mut options.view;
        match flag.as_str() {
            "--size" => {
                (view.width, view.height) = pair(value()?, 'x')?;
                if ![view.width, view.height]
                    .iter()
                    .all(|n| (1..=16_384).contains(n))
                {
                    return Err("--size must be between 1x1 and 16384x16384".into());
                }
            }
            "--spot" => {
                let name = value()?;
                let spot = SPOTS.iter().find(|s| s.0 == name);
                let spot = spot.ok_or(format!("no spot called '{name}' (try --help)"))?;
                (_, view.center_x, view.center_y, view.zoom) = *spot;
            }
            "--center" => {
                (view.center_x, view.center_y) = pair(value()?, ',')?;
                if !(view.center_x.is_finite() && view.center_y.is_finite()) {
                    return Err("--center needs two ordinary numbers".into());
                }
            }
            "--zoom" => {
                view.zoom = number(value()?)?;
                if !(view.zoom.is_finite() && view.zoom > 0.0) {
                    return Err("--zoom must be more than 0".into());
                }
            }
            "--steps" => {
                let steps = number(value()?)?;
                if steps == 0 {
                    return Err("--steps must be at least 1".into());
                }
                options.steps = Some(steps);
            }
            "--samples" => {
                options.samples = number(value()?)?;
                if !(1..=4).contains(&options.samples) {
                    return Err("--samples must be 1 to 4".into());
                }
            }
            "--palette" => {
                let name = value()?;
                options.palette = Palette::find(name)
                    .ok_or(format!("no palette called '{name}' (try --help)"))?;
            }
            "--output" => options.output = PathBuf::from(value()?),
            other => return Err(format!("unknown option '{other}' (try --help)").into()),
        }
    }

    // The deeper you zoom, the more steps it takes to see the detail.
    let auto = 400.0 + 200.0 * options.view.zoom.max(1.0).log2();
    options.view.max_steps = options.steps.unwrap_or(auto as u32);
    Ok(options)
}

fn number<T: FromStr>(text: &str) -> Result<T, String> {
    text.parse()
        .map_err(|_| format!("'{text}' isn't a number I can use"))
}

fn pair<T: FromStr>(text: &str, separator: char) -> Result<(T, T), String> {
    let (a, b) = text.split_once(separator).ok_or(format!(
        "expected two numbers with '{separator}' between them, not '{text}'"
    ))?;
    Ok((number(a)?, number(b)?))
}

fn print_help() {
    let spots: Vec<_> = SPOTS.iter().map(|s| s.0).collect();
    let palettes: Vec<_> = PALETTES.iter().map(|p| p.name).collect();
    println!(
        "\
Fractal Race: the Mandelbrot set in Rust

  cargo run --release -- draw [options]    draw a PNG
  cargo run --release -- race [options]    race Rust against Python

Both:
  --size 1920x1080      picture size (race: 960x540)
  --spot NAME           {}
  --center X,Y          where to look (a negative X is fine: --center -0.75,0.1)
  --zoom N              how close, from 1 up to about {MAX_ZOOM:e}
  --steps N             most steps per pixel (race: 500; draw: set from the zoom)
Draw only:
  --palette NAME        {}
  --samples 1-4         anti-aliasing: 2 averages 2 x 2 points per pixel (default)
  --output FILE         default fractal.png; replaces the file if it exists",
        spots.join(", "),
        palettes.join(", ")
    );
}

#[cfg(test)]
mod tests {
    use super::*;

    fn parse_words(words: &str) -> Result<Options, Box<dyn Error>> {
        let args: Vec<String> = words.split_whitespace().map(String::from).collect();
        parse(&args, (100, 50))
    }

    #[test]
    fn reads_options() {
        let o = parse_words("--size 64x32 --center -0.5,0.25 --zoom 8 --steps 99").unwrap();
        assert_eq!((o.view.width, o.view.height), (64, 32));
        assert_eq!((o.view.center_x, o.view.center_y), (-0.5, 0.25));
        assert_eq!((o.view.zoom, o.view.max_steps), (8.0, 99));
    }

    #[test]
    fn rejects_nonsense() {
        for bad in [
            "--size 0x10",
            "--size 10",
            "--zoom 0",
            "--zoom nan",
            "--center inf,0",
            "--steps 0",
            "--samples 9",
            "--palette beige",
            "--spot moon",
            "--zoom",
            "--wat",
        ] {
            assert!(parse_words(bad).is_err(), "accepted: {bad}");
        }
    }
}
