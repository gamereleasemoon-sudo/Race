module;

#include <algorithm>

export module race.car;

import race.track;

export namespace race {

class Car {
public:
    Car(const Track& track, double max_speed)
        : track_(track), max_speed_(max_speed) {}

    void accelerate(double amount = 0.15) {
        speed_ = std::min(speed_ + amount, max_speed_);
    }

    void brake() {
        speed_ = std::max(0.0, speed_ - 0.20);
    }

    void coast() {
        speed_ = std::max(0.0, speed_ - 0.05);
    }

    void update() {
        position_ = std::min(track_.length, position_ + speed_);
    }

    bool finished() const {
        return position_ >= track_.length;
    }

    double progress() const {
        return position_ / track_.length;
    }

    double speed() const {
        return speed_;
    }

private:
    Track track_;
    double max_speed_;
    double speed_ = 0.0;
    double position_ = 0.0;
};

}
