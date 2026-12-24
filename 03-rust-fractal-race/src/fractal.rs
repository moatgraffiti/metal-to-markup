//! The Mandelbrot set: the maths, and the two ways of looping over it.

use rayon::prelude::*;

/// Once z is this far from zero (squared) it can never come back. Any value
/// from 4 up works; a bigger one makes the colours blend more smoothly.
const ESCAPE: f64 = 65_536.0;

/// How tall a slice of the number plane the picture shows at zoom 1.
const FULL_HEIGHT: f64 = 2.5;

/// What happened to one point.
#[derive(Clone, Copy, Debug, Default, PartialEq)]
pub struct Point {
    /// Steps taken before escaping, or the limit if it never did.
    pub steps: u32,
    /// Distance from zero, squared, when we stopped.
    pub distance: f64,
}

/// Which part of the fractal to draw, and at what size.
#[derive(Clone, Copy, Debug)]
pub struct View {
    pub width: usize,
    pub height: usize,
    pub center_x: f64,
    pub center_y: f64,
    pub zoom: f64,
    pub max_steps: u32,
}

impl View {
    /// The distance between two neighbouring pixels.
    pub fn pixel_size(&self) -> f64 {
        FULL_HEIGHT / self.zoom / self.height as f64
    }

    /// Fill in one row of the picture. `row` is borrowed mutably: while this
    /// function has it, the compiler guarantees that nobody else can touch it.
    fn compute_row(&self, y: usize, row: &mut [Point]) {
        let size = self.pixel_size();
        // Rows count downwards, but up is positive on a graph: hence the minus.
        let cy = self.center_y - (y as f64 - self.height as f64 / 2.0) * size;
        for (x, point) in row.iter_mut().enumerate() {
            let cx = self.center_x + (x as f64 - self.width as f64 / 2.0) * size;
            *point = escape(cx, cy, self.max_steps);
        }
    }

    /// Compute the whole picture on one CPU core.
    pub fn compute(&self) -> Vec<Point> {
        let mut points = vec![Point::default(); self.width * self.height];
        points
            .chunks_mut(self.width)
            .enumerate()
            .for_each(|(y, row)| self.compute_row(y, row));
        points
    }

    /// Compute the whole picture on every CPU core. Compare it with `compute`:
    /// the only change is `chunks_mut` -> `par_chunks_mut`.
    pub fn compute_parallel(&self) -> Vec<Point> {
        let mut points = vec![Point::default(); self.width * self.height];
        points
            .par_chunks_mut(self.width)
            .enumerate()
            .for_each(|(y, row)| self.compute_row(y, row));
        points
    }
}

/// The whole fractal comes from this loop: z = z² + c, over and over.
///
/// z and c are complex numbers, written here as separate x and y parts.
/// python/mandelbrot.py does the same arithmetic in the same order.
fn escape(cx: f64, cy: f64, max_steps: u32) -> Point {
    let (mut x, mut y) = (0.0, 0.0);
    let mut distance = 0.0;
    for steps in 0..max_steps {
        let (xx, yy) = (x * x, y * y);
        distance = xx + yy;
        if distance > ESCAPE {
            return Point { steps, distance };
        }
        y = 2.0 * x * y + cy;
        x = xx - yy + cx;
    }
    Point {
        steps: max_steps,
        distance,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const VIEW: View = View {
        width: 97,
        height: 61,
        center_x: -0.65,
        center_y: 0.0,
        zoom: 1.0,
        max_steps: 200,
    };

    #[test]
    fn points_inside_the_set_never_escape() {
        for (x, y) in [(0.0, 0.0), (-1.0, 0.0), (-2.0, 0.0), (0.0, 1.0)] {
            assert_eq!(escape(x, y, 1000).steps, 1000, "({x}, {y})");
        }
    }

    #[test]
    fn points_outside_the_set_escape() {
        for (x, y) in [(1.0, 0.0), (0.0, 2.0), (-2.1, 0.0)] {
            assert!(escape(x, y, 1000).steps < 20, "({x}, {y})");
        }
    }

    #[test]
    fn one_core_and_all_cores_agree_exactly() {
        assert_eq!(VIEW.compute(), VIEW.compute_parallel());
    }
}
