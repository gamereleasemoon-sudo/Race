use crate::car::Input;
use crate::game::{Game, TOTAL_LAPS};
use crate::track::{TRACK_POINT_COUNT, WORLD_HEIGHT, WORLD_WIDTH};

static mut GAME: Option<Game> = None;

fn current_game() -> &'static mut Game {
    unsafe {
        let slot = &mut *core::ptr::addr_of_mut!(GAME);
        slot.get_or_insert_with(Game::new)
    }
}

#[panic_handler]
fn panic(_info: &core::panic::PanicInfo) -> ! {
    loop {}
}

#[no_mangle]
pub extern "C" fn race_init() {
    unsafe {
        *core::ptr::addr_of_mut!(GAME) = Some(Game::new());
    }
}

#[no_mangle]
pub extern "C" fn race_step(mask: i32, dt: f32) -> i32 {
    let input = Input {
        accelerate: mask & 1 != 0,
        brake: mask & 2 != 0,
        left: mask & 4 != 0,
        right: mask & 8 != 0,
    };
    let dt = if dt > 0.0 && dt < 0.05 {
        dt
    } else if dt >= 0.05 {
        0.05
    } else {
        1.0 / 60.0
    };
    let game = current_game();
    game.update(input, dt);
    game.status
}

#[no_mangle]
pub extern "C" fn race_status() -> i32 {
    current_game().status
}

#[no_mangle]
pub extern "C" fn race_total_laps() -> i32 {
    TOTAL_LAPS as i32
}

#[no_mangle]
pub extern "C" fn race_track_point_count() -> i32 {
    TRACK_POINT_COUNT as i32
}

#[no_mangle]
pub extern "C" fn race_track_x(index: i32) -> f32 {
    if index < 0 || index >= TRACK_POINT_COUNT as i32 {
        return 0.0;
    }
    current_game().track.points[index as usize].x
}

#[no_mangle]
pub extern "C" fn race_track_y(index: i32) -> f32 {
    if index < 0 || index >= TRACK_POINT_COUNT as i32 {
        return 0.0;
    }
    current_game().track.points[index as usize].y
}

#[no_mangle]
pub extern "C" fn race_track_width() -> f32 {
    current_game().track.width
}

#[no_mangle]
pub extern "C" fn race_world_width() -> f32 {
    WORLD_WIDTH
}

#[no_mangle]
pub extern "C" fn race_world_height() -> f32 {
    WORLD_HEIGHT
}

#[no_mangle]
pub extern "C" fn race_player_x() -> f32 {
    current_game().player.x
}

#[no_mangle]
pub extern "C" fn race_player_y() -> f32 {
    current_game().player.y
}

#[no_mangle]
pub extern "C" fn race_player_heading() -> f32 {
    current_game().player.heading
}

#[no_mangle]
pub extern "C" fn race_player_speed() -> f32 {
    current_game().player.speed
}

#[no_mangle]
pub extern "C" fn race_player_lap() -> i32 {
    current_game().player.lap as i32
}

#[no_mangle]
pub extern "C" fn race_player_progress() -> f32 {
    let game = current_game();
    game.player.progress / game.track.total_length
}

#[no_mangle]
pub extern "C" fn race_cpu_x() -> f32 {
    current_game().cpu.x
}

#[no_mangle]
pub extern "C" fn race_cpu_y() -> f32 {
    current_game().cpu.y
}

#[no_mangle]
pub extern "C" fn race_cpu_heading() -> f32 {
    current_game().cpu.heading
}

#[no_mangle]
pub extern "C" fn race_cpu_speed() -> f32 {
    current_game().cpu.speed
}

#[no_mangle]
pub extern "C" fn race_cpu_lap() -> i32 {
    current_game().cpu.lap as i32
}

#[no_mangle]
pub extern "C" fn race_cpu_progress() -> f32 {
    let game = current_game();
    game.cpu.progress / game.track.total_length
}
