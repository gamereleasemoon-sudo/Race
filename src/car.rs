use crate::math;
use crate::track::{Projection, Track, WORLD_HEIGHT, WORLD_WIDTH};

const ACCELERATION: f32 = 190.0;
const BRAKING: f32 = 310.0;
const COAST_DRAG: f32 = 28.0;
const GRASS_DRAG: f32 = 150.0;
const GRASS_MAX_SPEED: f32 = 72.0;
const STEERING_RATE: f32 = 3.1;

#[derive(Clone, Copy)]
pub struct Input {
    pub accelerate: bool,
    pub brake: bool,
    pub left: bool,
    pub right: bool,
}

impl Input {
    pub const NONE: Input = Input {
        accelerate: false,
        brake: false,
        left: false,
        right: false,
    };

    fn steering(self) -> f32 {
        (if self.right { 1.0 } else { 0.0 }) - (if self.left { 1.0 } else { 0.0 })
    }
}

pub struct Car {
    pub x: f32,
    pub y: f32,
    pub heading: f32,
    pub speed: f32,
    pub max_speed: f32,
    pub lap: u32,
    pub progress: f32,
    pub off_track: bool,
    lap_armed: bool,
}

impl Car {
    pub fn new(x: f32, y: f32, heading: f32, max_speed: f32, track: &Track) -> Car {
        let projection = track.project(x, y);
        Car {
            x,
            y,
            heading,
            speed: 0.0,
            max_speed,
            lap: 0,
            progress: projection.track_distance,
            off_track: false,
            lap_armed: false,
        }
    }

    pub fn update(&mut self, track: &Track, input: Input, dt: f32) {
        let current = track.project(self.x, self.y);
        self.off_track = current.offset_distance > track.width * 0.5;
        let speed_limit = if self.off_track {
            GRASS_MAX_SPEED
        } else {
            self.max_speed
        };

        if input.accelerate {
            self.speed += ACCELERATION * dt;
        } else if input.brake {
            self.speed -= BRAKING * dt;
        } else {
            self.speed -= COAST_DRAG * dt;
        }
        if self.off_track {
            self.speed -= GRASS_DRAG * dt;
        }
        self.speed = math::clamp(self.speed, 0.0, speed_limit);

        let steering = input.steering();
        if steering != 0.0 && self.speed > 0.5 {
            let speed_factor = math::clamp(self.speed / 55.0, 0.0, 1.0);
            self.heading =
                math::normalize_angle(self.heading + steering * STEERING_RATE * speed_factor * dt);
        }

        self.x += math::cos(self.heading) * self.speed * dt;
        self.y += math::sin(self.heading) * self.speed * dt;

        let old_x = self.x;
        let old_y = self.y;
        self.x = math::clamp(self.x, 12.0, WORLD_WIDTH - 12.0);
        self.y = math::clamp(self.y, 12.0, WORLD_HEIGHT - 12.0);
        if old_x != self.x || old_y != self.y {
            self.speed *= 0.45;
        }

        let next = track.project(self.x, self.y);
        self.off_track = next.offset_distance > track.width * 0.5;
        self.update_progress(track, next);
    }

    fn update_progress(&mut self, track: &Track, projection: Projection) {
        let total = track.total_length;
        if projection.offset_distance < track.width * 1.5 && self.progress > total * 0.1 {
            self.lap_armed = true;
        }

        if projection.offset_distance < track.width && self.lap_armed {
            let previous = self.progress;
            let current = projection.track_distance;
            if previous > total * 0.75 && current < total * 0.25 {
                self.lap += 1;
                self.lap_armed = false;
            } else if previous < total * 0.25 && current > total * 0.75 {
                self.lap = self.lap.saturating_sub(1);
                self.lap_armed = false;
            }
        }

        if projection.offset_distance < track.width * 2.0 {
            self.progress = projection.track_distance;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn steering_changes_heading_and_moves_the_car() {
        let track = Track::new();
        let start = track.points[0];
        let tangent = track.start_tangent();
        let mut car = Car::new(
            start.x,
            start.y,
            math::atan2(tangent.y, tangent.x),
            235.0,
            &track,
        );
        let initial_heading = car.heading;
        let initial_x = car.x;
        let initial_y = car.y;
        let input = Input {
            accelerate: true,
            brake: false,
            left: false,
            right: true,
        };
        for _ in 0..45 {
            car.update(&track, input, 1.0 / 60.0);
        }
        assert!(car.speed > 0.0);
        assert!((car.heading - initial_heading).abs() > 0.1);
        assert!(car.x != initial_x || car.y != initial_y);
    }

    #[test]
    fn a_car_cannot_steer_while_stationary() {
        let track = Track::new();
        let start = track.points[0];
        let mut car = Car::new(start.x, start.y, 0.0, 235.0, &track);
        let input = Input {
            accelerate: false,
            brake: false,
            left: true,
            right: false,
        };
        car.update(&track, input, 1.0 / 60.0);
        assert_eq!(car.heading, 0.0);
    }
}
