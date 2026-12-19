#include <iostream>
#include <random>

import race.game;

namespace {

void print_car(const char* name, double progress, double speed) {
    std::cout << name << ": " << static_cast<int>(progress * 100.0)
              << "%, speed " << speed << '\n';
}

void print_state(const race::Game& game) {
    print_car("Player", game.player_progress(), game.player_speed());
    print_car("CPU", game.cpu_progress(), game.cpu_speed());
}

}

int main() {
    race::Game game;
    std::mt19937 random{std::random_device{}()};
    std::uniform_real_distribution<double> opponent_acceleration{0.08, 0.18};

    std::cout << "Race! First to 60 units wins.\n";
    std::cout << "Commands: a = accelerate, b = brake, c = coast\n";

    while (!game.finished()) {
        print_state(game);
        std::cout << "> ";

        char command = 'c';
        if (!(std::cin >> command)) {
            std::cerr << "Input closed; simulation stopped.\n";
            return 1;
        }

        switch (command) {
        case 'a':
            game.accelerate();
            break;
        case 'b':
            game.brake();
            break;
        case 'c':
            game.coast();
            break;
        default:
            std::cout << "Unknown command; coasting.\n";
            game.coast();
            break;
        }

        game.update(opponent_acceleration(random));
    }

    print_state(game);
    std::cout << (game.player_wins() ? "Player" : "CPU") << " wins!\n";
    return 0;
}
