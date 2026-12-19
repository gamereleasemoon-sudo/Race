export module race.game;

import race.car;
import race.track;

export namespace race {

struct Game {
    Track track;
    Car player;
    Car opponent;
};

constexpr Game make_game() {
    const Track track{60.0, 8.0};
    return Game{track, make_car(track, 1.8), make_car(track, 1.6)};
}

void game_accelerate(Game* game) {
    car_accelerate(&game->player, 0.15);
}

void game_brake(Game* game) {
    car_brake(&game->player);
}

void game_coast(Game* game) {
    car_coast(&game->player);
}

void game_update(Game* game, double opponent_acceleration) {
    car_update(&game->player);
    car_accelerate(&game->opponent, opponent_acceleration);
    car_update(&game->opponent);
}

void game_reset(Game* game) {
    car_reset(&game->player);
    car_reset(&game->opponent);
}

bool game_finished(const Game* game) {
    return car_finished(&game->player) || car_finished(&game->opponent);
}

bool game_player_wins(const Game* game) {
    return car_finished(&game->player)
        && (!car_finished(&game->opponent)
            || car_progress(&game->player) >= car_progress(&game->opponent));
}

double game_player_progress(const Game* game) {
    return car_progress(&game->player);
}

double game_cpu_progress(const Game* game) {
    return car_progress(&game->opponent);
}

double game_player_speed(const Game* game) {
    return car_speed(&game->player);
}

double game_cpu_speed(const Game* game) {
    return car_speed(&game->opponent);
}

}
