//! Turning step counts into colours.

use crate::fractal::Point;

type Rgb = [f64; 3];

/// A named loop of colours. The last one blends back into the first.
pub struct Palette {
    pub name: &'static str,
    stops: &'static [Rgb],
}

pub const PALETTES: &[Palette] = &[
    Palette {
        name: "ember",
        stops: &[
            [12.0, 7.0, 30.0],
            [88.0, 16.0, 72.0],
            [200.0, 48.0, 48.0],
            [250.0, 150.0, 40.0],
            [255.0, 240.0, 190.0],
            [120.0, 60.0, 90.0],
        ],
    },
    Palette {
        name: "ocean",
        stops: &[
            [3.0, 10.0, 40.0],
            [8.0, 60.0, 120.0],
            [30.0, 150.0, 180.0],
            [235.0, 250.0, 240.0],
            [240.0, 180.0, 90.0],
            [60.0, 40.0, 70.0],
        ],
    },
    Palette {
        name: "forest",
        stops: &[
            [6.0, 20.0, 16.0],
            [20.0, 80.0, 50.0],
            [130.0, 170.0, 60.0],
            [250.0, 240.0, 180.0],
            [170.0, 90.0, 40.0],
        ],
    },
    Palette {
        name: "mono",
        stops: &[[10.0, 10.0, 12.0], [245.0, 245.0, 240.0]],
    },
];

impl Palette {
    /// `None` if there's no palette with that name: Rust has no null, so the
    /// caller has to deal with the "not found" case before using the result.
    pub fn find(name: &str) -> Option<&'static Palette> {
        PALETTES.iter().find(|p| p.name == name)
    }

    pub fn color(&self, point: Point, max_steps: u32) -> Rgb {
        if point.steps >= max_steps {
            return [0.0; 3]; // never escaped: inside the set
        }
        // Whole step counts would give hard bands of colour. How far past the
        // edge the point landed tells us the fraction in between.
        let fraction = 1.0 - (point.distance.log2() / 16.0).log2();
        let smooth = (f64::from(point.steps) + fraction).max(0.0);

        let position = smooth.sqrt() * 0.55;
        let index = position as usize;
        let from = self.stops[index % self.stops.len()];
        let to = self.stops[(index + 1) % self.stops.len()];
        let blend = position.fract();
        std::array::from_fn(|i| from[i] + (to[i] - from[i]) * blend)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn finds_palettes_by_name() {
        assert!(Palette::find("ember").is_some());
        assert!(Palette::find("beige").is_none());
    }

    #[test]
    fn colours_stay_in_range() {
        for palette in PALETTES {
            for steps in 0..500 {
                for distance in [65_537.0, 1e6, 4.2e9, 1e10] {
                    let color = palette.color(Point { steps, distance }, 500);
                    assert!(color.iter().all(|c| (0.0..=255.0).contains(c)));
                }
            }
        }
    }
}
