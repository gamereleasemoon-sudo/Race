export module race.car;

import race.track;

export namespace race {

class Car {
public:
    constexpr Car(const Track& track, double max_speed)
        : track_(track), max_speed_(max_speed) {}

    void accelerate(double amount = 0.15) {
        const double next = speed_ + amount;
        speed_ = next < max_speed_ ? next : max_speed_;
    }

    void brake() {
        const double next = speed_ - 0.20;
        speed_ = next > 0.0 ? next : 0.0;
    }

    void coast() {
        const double next = speed_ - 0.05;
        speed_ = next > 0.0 ? next : 0.0;
    }

    void update() {
        const double next = position_ + speed_;
        position_ = next < track_.length ? next : track_.length;
    }

    void reset() {
        speed_ = 0.0;
        position_ = 0.0;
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
