export module race.car;

import race.track;

namespace race::detail {

constexpr double accelerate_rate = 14.0;
constexpr double brake_rate = 24.0;
constexpr double coast_drag = 3.0;
constexpr double grass_drag = 18.0;
constexpr double steer_factor = 0.15;
constexpr double grass_fraction = 0.12;

}

export namespace race {

struct Car {
    double max_speed;
    double speed;
    double distance;
    double offset;
    int lap;
};

constexpr Car make_car(double max_speed) {
    return Car{max_speed, 0.0, 0.0, 0.0, 0};
}

void car_accelerate(Car* car, double dt) {
    const double next = car->speed + detail::accelerate_rate * dt;
    car->speed = next < car->max_speed ? next : car->max_speed;
}

void car_brake(Car* car, double dt) {
    const double next = car->speed - detail::brake_rate * dt;
    car->speed = next > 0.0 ? next : 0.0;
}

void car_coast(Car* car, double dt) {
    const double next = car->speed - detail::coast_drag * dt;
    car->speed = next > 0.0 ? next : 0.0;
}

void car_steer(Car* car, int direction, Track track, double dt) {
    const double limit = track.curve_amplitude + track.width / 2.0;
    const double next = car->offset + direction * car->speed * detail::steer_factor * dt;
    if (next < -limit) {
        car->offset = -limit;
    } else if (next > limit) {
        car->offset = limit;
    } else {
        car->offset = next;
    }
}

bool car_on_grass(const Car* car, Track track) {
    const double center = track_center(track, car->distance);
    const double margin = track.width * detail::grass_fraction;
    const double edge = track.width / 2.0 - margin;
    return car->offset < center - edge || car->offset > center + edge;
}

void car_update(Car* car, Track track, double dt) {
    if (car_on_grass(car, track)) {
        const double next = car->speed - detail::grass_drag * dt;
        car->speed = next > 0.0 ? next : 0.0;
    }
    double next = car->distance + car->speed * dt;
    while (next >= track.length) {
        next -= track.length;
        car->lap += 1;
    }
    car->distance = next;
}

void car_reset(Car* car) {
    car->speed = 0.0;
    car->distance = 0.0;
    car->offset = 0.0;
    car->lap = 0;
}

bool car_finished(const Car* car, Track track, int total_laps) {
    return car->lap >= total_laps;
}

double car_progress(const Car* car, Track track) {
    return car->distance / track.length;
}

int car_lap(const Car* car) {
    return car->lap;
}

double car_speed(const Car* car) {
    return car->speed;
}

}
