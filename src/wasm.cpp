import race.game;
import race.track;

namespace {

race::Game game = race::make_game();

}

extern "C" {

void race_init() {
    race::game_reset(&game);
}

int race_step(int mask, double dt) {
    if (dt <= 0.0) {
        dt = 1.0 / 60.0;
    }
    if (dt > 0.05) {
        dt = 0.05;
    }
    const race::Input input{
        (mask & 1) != 0,
        (mask & 2) != 0,
        (mask & 4) != 0,
        (mask & 8) != 0,
    };
    race::game_set_input(&game, input);
    race::game_update(&game, dt);
    return race::game_status(&game);
}

int race_status() {
    return race::game_status(&game);
}

double race_track_length() {
    return game.track.length;
}

double race_track_width() {
    return game.track.width;
}

double race_track_amplitude() {
    return game.track.curve_amplitude;
}

double race_track_center(double distance) {
    return race::track_center(game.track, distance);
}

double race_player_offset() {
    return race::game_player_offset(&game);
}

double race_player_progress() {
    return race::game_player_progress(&game);
}

double race_player_speed() {
    return race::game_player_speed(&game);
}

double race_cpu_offset() {
    return race::game_cpu_offset(&game);
}

double race_cpu_progress() {
    return race::game_cpu_progress(&game);
}

double race_cpu_speed() {
    return race::game_cpu_speed(&game);
}

int race_player_lap() {
    return race::game_player_lap(&game);
}

int race_cpu_lap() {
    return race::game_cpu_lap(&game);
}

int race_total_laps() {
    return race::game_total_laps();
}

}
