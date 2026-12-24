//! Rendering a view to a PNG file.

use std::{error::Error, fs::File, io::BufWriter, path::Path};

use rayon::prelude::*;

use crate::{fractal::View, palette::Palette};

/// Draw `view` as RGB bytes. With `samples` = 2, every pixel is the average of
/// a 2 x 2 block of points, which smooths away the speckle.
pub fn draw(view: &View, palette: &Palette, samples: usize) -> Vec<u8> {
    let fine = View {
        width: view.width * samples,
        height: view.height * samples,
        ..*view
    };
    let points = fine.compute_parallel();

    let mut bytes = vec![0; view.width * view.height * 3];
    bytes
        .par_chunks_mut(view.width * 3)
        .zip(points.par_chunks(fine.width * samples))
        .for_each(|(row, block)| {
            for (x, pixel) in row.chunks_mut(3).enumerate() {
                let mut total = [0.0; 3];
                for line in block.chunks(fine.width) {
                    for &point in &line[x * samples..(x + 1) * samples] {
                        let color = palette.color(point, view.max_steps);
                        for (sum, c) in total.iter_mut().zip(color) {
                            *sum += c;
                        }
                    }
                }
                for (byte, sum) in pixel.iter_mut().zip(total) {
                    *byte = (sum / (samples * samples) as f64).round() as u8;
                }
            }
        });
    bytes
}

/// Each `?` means "if this failed, stop and hand the error to my caller".
pub fn save(path: &Path, view: &View, rgb: &[u8]) -> Result<(), Box<dyn Error>> {
    let file = BufWriter::new(File::create(path)?);
    let mut encoder = png::Encoder::new(file, view.width as u32, view.height as u32);
    encoder.set_color(png::ColorType::Rgb);
    encoder.set_depth(png::BitDepth::Eight);
    let mut writer = encoder.write_header()?;
    writer.write_image_data(rgb)?;
    writer.finish()?;
    Ok(())
}
