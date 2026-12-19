export module race.game;

import race.car;
import race.track;

export namespace race {

struct Input {
    bool accelerate;
    bool brake;
    bool left;
    bool right;
};

struct Game {
    Track track;
    Car player;
    Car cpu;
    Input input;
    int status;
};

constexpr int status_racing = 0;
constexpr int status_player_wins = 1;
constexpr int status_cpu_wins = 2;

constexpr double cpu_lane_offset = 1.0;
constexpr int total_laps = 3;

constexpr Game make_game() {
    const Track track = make_track();
    Game game{track, make_car(32.0), make_car(30.0), Input{false, false, false, false}, status_racing};
    game.cpu.offset = track_center(track, 0.0) + cpu_lane_offset;
    return game;
}

void game_set_input(Game* game, Input input);

void game_update(Game* game, double dt);

void game_reset(Game* game);

int game_status(const Game* game);

double game_player_progress(const Game* game);

double game_cpu_progress(const Game* game);

double game_player_speed(const Game* game);

double game_cpu_speed(const Game* game);

double game_player_offset(const Game* game);

double game_cpu_offset(const Game* game);

int game_player_lap(const Game* game);

int game_cpu_lap(const Game* game);

int game_total_laps();

}

namespace race::detail {

race::Input cpu_input(const race::Game* game) {
    const double center = race::track_center(game->track, game->cpu.distance);
    double target = center + race::cpu_lane_offset;

    const double gap = game->player.distance - game->cpu.distance;
    const bool alongside = gap > -3.0 && gap < 3.0;
    double lane_delta = game->player.offset - (center + race::cpu_lane_offset);
    if (lane_delta < 0.0) {
        lane_delta = -lane_delta;
    }
    if (alongside && lane_delta < 1.0) {
        target = center - race::cpu_lane_offset;
    }

    race::Input input{false, false, false, false};
    if (game->cpu.offset < target - 0.05) {
        input.right = true;
    } else if (game->cpu.offset > target + 0.05) {
        input.left = true;
    }
    input.accelerate = game->cpu.speed < game->cpu.max_speed * 0.92;
    return input;
}

void apply_input(race::Car* car, race::Input input, race::Track track, double dt) {
    if (input.accelerate) {
        race::car_accelerate(car, dt);
    } else if (input.brake) {
        race::car_brake(car, dt);
    } else {
        race::car_coast(car, dt);
    }
    const int steer = (input.right ? 1 : 0) - (input.left ? 1 : 0);
    if (steer != 0) {
        race::car_steer(car, steer, track, dt);
    }
}

}

namespace race {

void game_set_input(Game* game, Input input) {
    game->input = input;
}

void game_update(Game* game, double dt) {
    if (game->status != status_racing) {
        return;
    }

    detail::apply_input(&game->player, game->input, game->track, dt);
    detail::apply_input(&game->cpu, detail::cpu_input(game), game->track, dt);
    car_update(&game->player, game->track, dt);
    car_update(&game->cpu, game->track, dt);

    const bool player_done = car_finished(&game->player, total_laps);
    const bool cpu_done = car_finished(&game->cpu, total_laps);
    if (player_done && cpu_done) {
        const double player_distance = game->player.lap * game->track.length + game->player.distance;
        const double cpu_distance = game->cpu.lap * game->track.length + game->cpu.distance;
        game->status = player_distance >= cpu_distance ? status_player_wins : status_cpu_wins;
    } else if (player_done) {
        game->status = status_player_wins;
    } else if (cpu_done) {
        game->status = status_cpu_wins;
    }
}

void game_reset(Game* game) {
    car_reset(&game->player);
    car_reset(&game->cpu);
    game->cpu.offset = track_center(game->track, 0.0) + cpu_lane_offset;
    game->input = Input{false, false, false, false};
    game->status = status_racing;
}

int game_status(const Game* game) {
    return game->status;
}

double game_player_progress(const Game* game) {
    return car_progress(&game->player, game->track);
}

double game_cpu_progress(const Game* game) {
    return car_progress(&game->cpu, game->track);
}

double game_player_speed(const Game* game) {
    return car_speed(&game->player);
}

double game_cpu_speed(const Game* game) {
    return car_speed(&game->cpu);
}

double game_player_offset(const Game* game) {
    return game->player.offset;
}

double game_cpu_offset(const Game* game) {
    return game->cpu.offset;
}

int game_player_lap(const Game* game) {
    return car_lap(&game->player);
}

int game_cpu_lap(const Game* game) {
    return car_lap(&game->cpu);
}

int game_total_laps() {
    return total_laps;
}

}
