use crate::car::{Car, Input};
use crate::math;
use crate::track::{Point, Track};

pub const TOTAL_LAPS: u32 = 3;
pub const STATUS_RACING: i32 = 0;
pub const STATUS_PLAYER_WINS: i32 = 1;
pub const STATUS_CPU_WINS: i32 = 2;

pub struct Game {
    pub track: Track,
    pub player: Car,
    pub cpu: Car,
    pub status: i32,
}

impl Default for Game {
    fn default() -> Game {
        Game::new()
    }
}

impl Game {
    pub fn new() -> Game {
        let track = Track::new();
        let start = track.points[0];
        let tangent = track.start_tangent();
        let normal = Point {
            x: -tangent.y,
            y: tangent.x,
        };
        let heading = math::atan2(tangent.y, tangent.x);
        let player = Car::new(
            start.x - normal.x * 23.0,
            start.y - normal.y * 23.0,
            heading,
            235.0,
            &track,
        );
        let cpu = Car::new(
            start.x + normal.x * 23.0,
            start.y + normal.y * 23.0,
            heading,
            220.0,
            &track,
        );
        Game {
            track,
            player,
            cpu,
            status: STATUS_RACING,
        }
    }

    pub fn update(&mut self, input: Input, dt: f32) {
        if self.status != STATUS_RACING {
            return;
        }
        let cpu_input = self.cpu_input();
        self.player.update(&self.track, input, dt);
        self.cpu.update(&self.track, cpu_input, dt);

        let player_done = self.player.lap >= TOTAL_LAPS;
        let cpu_done = self.cpu.lap >= TOTAL_LAPS;
        if player_done && cpu_done {
            let player_distance =
                self.player.lap as f32 * self.track.total_length + self.player.progress;
            let cpu_distance = self.cpu.lap as f32 * self.track.total_length + self.cpu.progress;
            self.status = if player_distance >= cpu_distance {
                STATUS_PLAYER_WINS
            } else {
                STATUS_CPU_WINS
            };
        } else if player_done {
            self.status = STATUS_PLAYER_WINS;
        } else if cpu_done {
            self.status = STATUS_CPU_WINS;
        }
    }

    fn cpu_input(&self) -> Input {
        let target = self.track.point_at_distance(self.cpu.progress + 115.0);
        let desired_heading = math::atan2(target.y - self.cpu.y, target.x - self.cpu.x);
        let error = math::normalize_angle(desired_heading - self.cpu.heading);
        let mut input = Input::NONE;
        if error > 0.045 {
            input.right = true;
        } else if error < -0.045 {
            input.left = true;
        }

        let error_size = math::abs(error);
        let target_speed = if error_size > 0.65 {
            85.0
        } else if error_size > 0.25 {
            145.0
        } else {
            self.cpu.max_speed * 0.9
        };
        if self.cpu.speed < target_speed {
            input.accelerate = true;
        } else if self.cpu.speed > target_speed + 18.0 {
            input.brake = true;
        }
        input
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn new_game_has_two_distinct_cars_on_the_track() {
        let game = Game::new();
        let player_position = Point {
            x: game.player.x,
            y: game.player.y,
        };
        let cpu_position = Point {
            x: game.cpu.x,
            y: game.cpu.y,
        };
        assert!(player_position.subtract(cpu_position).length() > 20.0);
        assert!(
            game.track
                .project(game.player.x, game.player.y)
                .offset_distance
                < game.track.width
        );
        assert!(game.track.project(game.cpu.x, game.cpu.y).offset_distance < game.track.width);
    }

    #[test]
    fn cpu_can_complete_the_race() {
        let mut game = Game::new();
        for _ in 0..60 * 60 {
            game.update(Input::NONE, 1.0 / 60.0);
            if game.status != STATUS_RACING {
                break;
            }
        }
        assert_eq!(game.status, STATUS_CPU_WINS);
        assert_eq!(game.cpu.lap, TOTAL_LAPS);
    }
}
