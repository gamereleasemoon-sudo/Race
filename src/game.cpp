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

constexpr Game make_game() {
    const Track track = make_track();
    return Game{track, make_car(32.0, track), make_car(30.0, track), Input{false, false, false, false}, status_racing};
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

}

namespace race::detail {

race::Input cpu_input(const race::Game* game) {
    const double phase = game->cpu.distance / 80.0;
    const long whole = static_cast<long>(phase);
    const double frac = phase - static_cast<double>(whole);
    const double triangle = frac < 0.5 ? frac * 2.0 : 2.0 - frac * 2.0;
    const double target = game->track.width * (0.2 + 0.6 * triangle);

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

    const bool player_done = car_finished(&game->player, game->track);
    const bool cpu_done = car_finished(&game->cpu, game->track);
    if (player_done && cpu_done) {
        game->status = game->player.distance >= game->cpu.distance ? status_player_wins : status_cpu_wins;
    } else if (player_done) {
        game->status = status_player_wins;
    } else if (cpu_done) {
        game->status = status_cpu_wins;
    }
}

void game_reset(Game* game) {
    car_reset(&game->player, game->track);
    car_reset(&game->cpu, game->track);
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

}
