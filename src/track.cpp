export module race.track;

export namespace race {

struct Track {
    double length;
    double width;
};

constexpr Track make_track() {
    return Track{500.0, 4.0};
}

}
