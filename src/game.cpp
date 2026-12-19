module;

#include <iostream>
#include <random>

export module race.game;

import race.car;
import race.track;

export namespace race {

class Game {
public:
    int run() {
        const Track track{60.0, 8.0};
        Car player{track, 1.8};
        Car opponent{track, 1.6};

        std::mt19937 random{std::random_device{}()};
        std::uniform_real_distribution<double> opponent_acceleration{0.08, 0.18};

        std::cout << "Race! First to " << track.length << " units wins.\n";
        std::cout << "Commands: a = accelerate, b = brake, c = coast\n";

        while (!player.finished() && !opponent.finished()) {
            print_car("Player", player);
            print_car("CPU", opponent);
            std::cout << "> ";

            char command = 'c';
            if (!(std::cin >> command)) {
                std::cerr << "Input closed; simulation stopped.\n";
                return 1;
            }

            switch (command) {
            case 'a':
                player.accelerate();
                break;
            case 'b':
                player.brake();
                break;
            case 'c':
                player.coast();
                break;
            default:
                std::cout << "Unknown command; coasting.\n";
                player.coast();
                break;
            }

            player.update();
            opponent.accelerate(opponent_acceleration(random));
            opponent.update();
        }

        print_car("Player", player);
        print_car("CPU", opponent);

        const bool player_wins = player.finished()
            && (!opponent.finished() || player.progress() >= opponent.progress());
        std::cout << (player_wins ? "Player" : "CPU") << " wins!\n";
        return 0;
    }

private:
    static void print_car(const char* name, const Car& car) {
        std::cout << name << ": " << static_cast<int>(car.progress() * 100.0)
                  << "%, speed " << car.speed() << '\n';
    }
};

}
