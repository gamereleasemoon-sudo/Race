export module race.game;

import race.car;
import race.track;

export namespace race {

class Game {
public:
    constexpr Game()
        : track_{60.0, 8.0}, player_(track_, 1.8), opponent_(track_, 1.6) {}

    void accelerate() {
        player_.accelerate();
    }

    void brake() {
        player_.brake();
    }

    void coast() {
        player_.coast();
    }

    void update(double opponent_acceleration) {
        player_.update();
        opponent_.accelerate(opponent_acceleration);
        opponent_.update();
    }

    void reset() {
        player_.reset();
        opponent_.reset();
    }

    bool finished() const {
        return player_.finished() || opponent_.finished();
    }

    bool player_wins() const {
        return player_.finished()
            && (!opponent_.finished() || player_.progress() >= opponent_.progress());
    }

    double player_progress() const {
        return player_.progress();
    }

    double cpu_progress() const {
        return opponent_.progress();
    }

    double player_speed() const {
        return player_.speed();
    }

    double cpu_speed() const {
        return opponent_.speed();
    }

private:
    Track track_;
    Car player_;
    Car opponent_;
};

}
