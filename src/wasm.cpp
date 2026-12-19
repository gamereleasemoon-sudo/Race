import race.game;

namespace {

race::Game game{};

}

extern "C" {

void race_init() {
    game.reset();
}

int race_step(int command, double opponent_acceleration) {
    if (game.finished()) {
        return game.player_wins() ? 1 : 2;
    }

    if (command == 0) {
        game.accelerate();
    } else if (command == 1) {
        game.brake();
    } else {
        game.coast();
    }

    game.update(opponent_acceleration);

    if (!game.finished()) {
        return 0;
    }
    return game.player_wins() ? 1 : 2;
}

int race_player_progress() {
    return static_cast<int>(game.player_progress() * 100.0);
}

int race_cpu_progress() {
    return static_cast<int>(game.cpu_progress() * 100.0);
}

int race_player_speed() {
    return static_cast<int>(game.player_speed() * 100.0);
}

int race_cpu_speed() {
    return static_cast<int>(game.cpu_speed() * 100.0);
}

}
