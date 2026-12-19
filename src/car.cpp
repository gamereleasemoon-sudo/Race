export module race.car;

import race.track;

export namespace race {

struct Car {
    Track track;
    double max_speed;
    double speed;
    double position;
};

constexpr Car make_car(Track track, double max_speed) {
    return Car{track, max_speed, 0.0, 0.0};
}

void car_accelerate(Car* car, double amount) {
    const double next = car->speed + amount;
    car->speed = next < car->max_speed ? next : car->max_speed;
}

void car_brake(Car* car) {
    const double next = car->speed - 0.20;
    car->speed = next > 0.0 ? next : 0.0;
}

void car_coast(Car* car) {
    const double next = car->speed - 0.05;
    car->speed = next > 0.0 ? next : 0.0;
}

void car_update(Car* car) {
    const double next = car->position + car->speed;
    car->position = next < car->track.length ? next : car->track.length;
}

void car_reset(Car* car) {
    car->speed = 0.0;
    car->position = 0.0;
}

bool car_finished(const Car* car) {
    return car->position >= car->track.length;
}

double car_progress(const Car* car) {
    return car->position / car->track.length;
}

double car_speed(const Car* car) {
    return car->speed;
}

}
