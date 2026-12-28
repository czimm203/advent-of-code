use std::{cmp::max, fs, io::{self, Read}};

fn main() -> io::Result<()> {
    let mut file = fs::File::open("data/day3.txt")?;
    let mut buf = String::new();
    let _ = file.read_to_string(&mut buf)?;
    
    let grid = Grid::new(buf);

    part1(&grid);
    part2(&grid);

    Ok(())
}

fn part1(grid: &Grid) {
    let rows = grid.buf.chunks_exact(grid.x).enumerate();
    let mut num_squares = 0;
    for (j, line) in rows {
        for (i, c) in line.iter().enumerate() {
            if *c == b'#' {
                let max_size = (grid.x-i).min(grid.y-j);
                for size in 1..max_size {
                    let ll = *grid.get(i, j+size).unwrap_or(&0) == b'#';
                    let ur = *grid.get(i+size, j).unwrap_or(&0) == b'#';
                    let lr = *grid.get(i+size, j+size).unwrap_or(&0) == b'#';
                    if ll && ur && lr {
                        num_squares += 1;
                    }
                }
            }
        }
    }
    println!("Part 1: {}", num_squares);
}

fn part2(grid: &Grid) {
    let rows = grid.buf.chunks_exact(grid.x).enumerate();
    let mut num_squares = 0;
    for (j0, line) in rows {
        for (i0, &c) in line.iter().enumerate() {
            let i0 = i0 as isize;
            let j0 = j0 as isize;
            if c == b'#' {
                for dx in 1..(grid.x as isize - i0) {
                    for dy in 0..(grid.y as isize - j0) {
                        let ur = *grid.get_signed(i0+dx, j0+dy).unwrap_or(&0) == b'#';
                        let lr = *grid.get_signed(i0+dx-dy, j0+dy+dx).unwrap_or(&0) == b'#';
                        let ll = *grid.get_signed(i0-dy, j0+dx).unwrap_or(&0) == b'#';
                        if ll && ur && lr {
                            num_squares += 1;
                        }
                    }
                }
            }
        }
    }
    println!("Part 2: {}", num_squares);
}

#[derive(Debug)]
struct Grid {
    buf: Vec<u8>,
    x: usize,
    y: usize
}

impl Grid {
    pub fn new(mut data: String) -> Self {
        let x = data.lines().next().map_or(0, |line| line.len());
        let y = data.lines().count();
        data.retain(|c| c != '\n' && c != '\r');

        Self {
            buf: data.into_bytes(),
            x: x,
            y: y
        }
    }

    pub fn get(&self, x: usize, y: usize) -> Option<&u8> {
        if x >= self.x || y >= self.y {
            None
        } else {
            self.buf.get(y * self.x + x)
        }
    }

    pub fn get_signed(&self, x: isize, y: isize) -> Option<&u8> {
        if x >= self.x as isize || y >= self.y as isize  || x < 0 || y < 0 {
            None
        } else {
            self.buf.get(y as usize * self.x + x as usize)
        }
    }

    pub fn get_mut(&mut self, x: usize, y: usize) -> Option<&mut u8> {
        if x >= self.x || y >= self.y {
            None
        } else {
            self.buf.get_mut(y * self.x + x)
        }
    }
}
