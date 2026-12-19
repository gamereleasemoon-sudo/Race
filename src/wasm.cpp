import race.game;

namespace {

race::Game game = race::make_game();

}

extern "C" {

void race_init() {
    race::game_reset(&game);
}

int race_step(int command, double opponent_acceleration) {
    if (race::game_finished(&game)) {
        return race::game_player_wins(&game) ? 1 : 2;
    }

    if (command == 0) {
        race::game_accelerate(&game);
    } else if (command == 1) {
        race::game_brake(&game);
    } else {
        race::game_coast(&game);
    }

    race::game_update(&game, opponent_acceleration);

    if (!race::game_finished(&game)) {
        return 0;
    }
    return race::game_player_wins(&game) ? 1 : 2;
}

int race_player_progress() {
    return static_cast<int>(race::game_player_progress(&game) * 100.0);
}

int race_cpu_progress() {
    return static_cast<int>(race::game_cpu_progress(&game) * 100.0);
}

int race_player_speed() {
    return static_cast<int>(race::game_player_speed(&game) * 100.0);
}

int race_cpu_speed() {
    return static_cast<int>(race::game_cpu_speed(&game) * 100.0);
}

}
