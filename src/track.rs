use crate::math;

pub const TRACK_POINT_COUNT: usize = 160;
pub const WORLD_WIDTH: f32 = 1_000.0;
pub const WORLD_HEIGHT: f32 = 700.0;
pub const TRACK_WIDTH: f32 = 104.0;

#[derive(Clone, Copy, Debug)]
pub struct Point {
    pub x: f32,
    pub y: f32,
}

impl Point {
    pub fn subtract(self, other: Point) -> Point {
        Point {
            x: self.x - other.x,
            y: self.y - other.y,
        }
    }

    pub fn length(self) -> f32 {
        math::sqrt(self.x * self.x + self.y * self.y)
    }

    pub fn normalized(self) -> Point {
        let length = self.length();
        if length == 0.0 {
            Point { x: 1.0, y: 0.0 }
        } else {
            Point {
                x: self.x / length,
                y: self.y / length,
            }
        }
    }
}

#[derive(Clone, Copy, Debug)]
pub struct Projection {
    pub track_distance: f32,
    pub offset_distance: f32,
    pub segment: usize,
}

pub struct Track {
    pub points: [Point; TRACK_POINT_COUNT],
    pub cumulative: [f32; TRACK_POINT_COUNT + 1],
    pub total_length: f32,
    pub width: f32,
}

impl Default for Track {
    fn default() -> Track {
        Track::new()
    }
}

impl Track {
    pub fn new() -> Track {
        let mut points = [Point { x: 0.0, y: 0.0 }; TRACK_POINT_COUNT];
        for (index, point) in points.iter_mut().enumerate() {
            let angle = index as f32 / TRACK_POINT_COUNT as f32 * math::TAU;
            let radius_x = 320.0 + 15.0 * math::sin(3.0 * angle);
            let radius_y = 210.0 + 12.0 * math::sin(2.0 * angle);
            point.x = WORLD_WIDTH * 0.5 + radius_x * math::cos(angle);
            point.y = WORLD_HEIGHT * 0.5 + radius_y * math::sin(angle);
        }

        let mut cumulative = [0.0; TRACK_POINT_COUNT + 1];
        for index in 0..TRACK_POINT_COUNT {
            let next = (index + 1) % TRACK_POINT_COUNT;
            cumulative[index + 1] =
                cumulative[index] + points[index].subtract(points[next]).length();
        }
        Track {
            points,
            cumulative,
            total_length: cumulative[TRACK_POINT_COUNT],
            width: TRACK_WIDTH,
        }
    }

    pub fn project(&self, x: f32, y: f32) -> Projection {
        let point = Point { x, y };
        let mut best_distance = f32::MAX;
        let mut best_track_distance = 0.0;
        let mut best_segment = 0;

        for index in 0..TRACK_POINT_COUNT {
            let next = (index + 1) % TRACK_POINT_COUNT;
            let start = self.points[index];
            let segment = start.subtract(self.points[next]);
            let segment_length_squared = segment.x * segment.x + segment.y * segment.y;
            let relative = point.subtract(start);
            let t = if segment_length_squared == 0.0 {
                0.0
            } else {
                math::clamp(
                    (relative.x * -segment.x + relative.y * -segment.y) / segment_length_squared,
                    0.0,
                    1.0,
                )
            };
            let closest = Point {
                x: start.x + (self.points[next].x - start.x) * t,
                y: start.y + (self.points[next].y - start.y) * t,
            };
            let difference = point.subtract(closest);
            let distance_squared = difference.x * difference.x + difference.y * difference.y;
            if distance_squared < best_distance {
                best_distance = distance_squared;
                best_track_distance = self.cumulative[index]
                    + (self.cumulative[index + 1] - self.cumulative[index]) * t;
                best_segment = index;
            }
        }

        if best_track_distance >= self.total_length {
            best_track_distance = 0.0;
        }
        Projection {
            track_distance: best_track_distance,
            offset_distance: math::sqrt(best_distance),
            segment: best_segment,
        }
    }

    pub fn point_at_distance(&self, distance: f32) -> Point {
        let mut target = distance % self.total_length;
        if target < 0.0 {
            target += self.total_length;
        }
        for index in 0..TRACK_POINT_COUNT {
            if target <= self.cumulative[index + 1] {
                let segment_length = self.cumulative[index + 1] - self.cumulative[index];
                let t = if segment_length == 0.0 {
                    0.0
                } else {
                    (target - self.cumulative[index]) / segment_length
                };
                let next = (index + 1) % TRACK_POINT_COUNT;
                return Point {
                    x: self.points[index].x + (self.points[next].x - self.points[index].x) * t,
                    y: self.points[index].y + (self.points[next].y - self.points[index].y) * t,
                };
            }
        }
        self.points[0]
    }

    pub fn start_tangent(&self) -> Point {
        let previous = self.points[TRACK_POINT_COUNT - 1];
        let next = self.points[1];
        next.subtract(previous).normalized()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn track_is_a_large_closed_circuit() {
        let track = Track::new();
        assert!(track.total_length > 1_500.0);
        let first = track.points[0];
        let last = track.points[TRACK_POINT_COUNT - 1];
        assert!(first.subtract(last).length() < 100.0);
        let min_x = track
            .points
            .iter()
            .fold(f32::MAX, |value, point| value.min(point.x));
        let max_x = track
            .points
            .iter()
            .fold(f32::MIN, |value, point| value.max(point.x));
        assert!(max_x - min_x > 600.0);
    }

    #[test]
    fn projection_follows_the_centerline() {
        let track = Track::new();
        let point = track.point_at_distance(track.total_length * 0.37);
        let projection = track.project(point.x, point.y);
        assert!(projection.offset_distance < 0.01);
        assert!((projection.track_distance - track.total_length * 0.37).abs() < 1.0);
    }

    #[test]
    fn bends_have_room_for_the_road_width() {
        let track = Track::new();
        let mut minimum_radius = f32::MAX;
        for index in 0..TRACK_POINT_COUNT {
            let previous = track.points[(index + TRACK_POINT_COUNT - 1) % TRACK_POINT_COUNT];
            let current = track.points[index];
            let next = track.points[(index + 1) % TRACK_POINT_COUNT];
            let ab = previous.subtract(current).length();
            let bc = current.subtract(next).length();
            let ca = next.subtract(previous).length();
            let area = math::abs(
                (current.x - previous.x) * (next.y - previous.y)
                    - (current.y - previous.y) * (next.x - previous.x),
            ) * 0.5;
            let radius = if area == 0.0 {
                f32::MAX
            } else {
                ab * bc * ca / (4.0 * area)
            };
            minimum_radius = if radius < minimum_radius {
                radius
            } else {
                minimum_radius
            };
        }
        assert!(minimum_radius > track.width * 0.5);
    }
}
