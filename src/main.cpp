#include <cstdio>

import race.game;

namespace {

struct Random {
    unsigned int state;
};

unsigned int next_random(Random* random) {
    random->state = random->state * 1664525u + 1013904223u;
    return random->state;
}

double next_acceleration(Random* random) {
    const double unit = static_cast<double>(next_random(random)) / 4294967295.0;
    return 0.08 + unit * 0.10;
}

void print_car(const char* name, double progress, double speed) {
    std::printf("%s: %d%%, speed %.2f\n", name, static_cast<int>(progress * 100.0), speed);
}

void print_state(const race::Game* game) {
    print_car("Player", race::game_player_progress(game), race::game_player_speed(game));
    print_car("CPU", race::game_cpu_progress(game), race::game_cpu_speed(game));
}

}

int main() {
    race::Game game = race::make_game();
    Random random{1u};

    std::printf("Race! First to 60 units wins.\n");
    std::printf("Commands: a = accelerate, b = brake, c = coast\n");

    while (!race::game_finished(&game)) {
        print_state(&game);
        std::printf("> ");

        char command = 'c';
        if (std::scanf(" %c", &command) != 1) {
            std::fprintf(stderr, "Input closed; simulation stopped.\n");
            return 1;
        }

        switch (command) {
        case 'a':
            race::game_accelerate(&game);
            break;
        case 'b':
            race::game_brake(&game);
            break;
        case 'c':
            race::game_coast(&game);
            break;
        default:
            std::printf("Unknown command; coasting.\n");
            race::game_coast(&game);
            break;
        }

        race::game_update(&game, next_acceleration(&random));
    }

    print_state(&game);
    std::printf("%s wins!\n", race::game_player_wins(&game) ? "Player" : "CPU");
    return 0;
}
