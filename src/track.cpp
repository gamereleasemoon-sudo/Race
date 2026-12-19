export module race.track;

export namespace race {

struct Track {
    double length;
    double width;
    double curve_amplitude;
    double curve_wavelength;
};

constexpr Track make_track() {
    return Track{500.0, 4.0, 3.0, 250.0};
}

constexpr double track_center(const Track& track, double distance) {
    double phase = distance / track.curve_wavelength;
    phase -= static_cast<double>(static_cast<long>(phase));
    double wave = 0.0;
    if (phase < 0.25) {
        const double t = phase * 4.0;
        wave = t * t * (3.0 - 2.0 * t);
    } else if (phase < 0.75) {
        const double t = (phase - 0.25) * 2.0;
        wave = 1.0 - 2.0 * (t * t * (3.0 - 2.0 * t));
    } else {
        const double t = (phase - 0.75) * 4.0;
        wave = -1.0 + (t * t * (3.0 - 2.0 * t));
    }
    return track.curve_amplitude * wave;
}

}
