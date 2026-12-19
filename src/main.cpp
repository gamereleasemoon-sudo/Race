#include <cerrno>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

import race.car;
import race.game;
import race.track;

namespace {

class Terminal {
public:
    bool begin() {
        if (tcgetattr(STDIN_FILENO, &saved_) != 0) {
            return false;
        }
        termios raw = saved_;
        raw.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
            return false;
        }
        const int flags = fcntl(STDIN_FILENO, F_GETFL);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
        active_ = true;
        std::fputs("\033[?25l\033[2J", stdout);
        return true;
    }

    ~Terminal() {
        if (active_) {
            tcsetattr(STDIN_FILENO, TCSANOW, &saved_);
            std::fputs("\033[0m\033[?25h\n", stdout);
        }
    }

private:
    termios saved_{};
    bool active_ = false;
};

void terminal_size(int* cols, int* rows) {
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0 && size.ws_row > 0) {
        *cols = size.ws_col;
        *rows = size.ws_row;
    } else {
        *cols = 80;
        *rows = 24;
    }
}

void handle_key(race::Game* game, char c, bool* quit, bool* restart) {
    switch (c) {
    case 'w':
    case 'W':
        race::car_accelerate(&game->player, 0.12);
        break;
    case 's':
    case 'S':
        race::car_brake(&game->player, 0.08);
        break;
    case 'a':
    case 'A':
        race::car_steer(&game->player, -1, game->track, 0.09);
        break;
    case 'd':
    case 'D':
        race::car_steer(&game->player, 1, game->track, 0.09);
        break;
    case 'q':
    case 'Q':
        *quit = true;
        break;
    case 'r':
    case 'R':
        *restart = true;
        break;
    default:
        break;
    }
}

void handle_arrow(race::Game* game, char c) {
    switch (c) {
    case 'A':
        race::car_accelerate(&game->player, 0.12);
        break;
    case 'B':
        race::car_brake(&game->player, 0.08);
        break;
    case 'C':
        race::car_steer(&game->player, 1, game->track, 0.09);
        break;
    case 'D':
        race::car_steer(&game->player, -1, game->track, 0.09);
        break;
    default:
        break;
    }
}

bool poll_input(race::Game* game, bool* quit, bool* restart) {
    char buf[64];
    const ssize_t count = read(STDIN_FILENO, buf, sizeof buf);
    if (count == 0) {
        return false;
    }
    if (count < 0) {
        return errno == EAGAIN || errno == EWOULDBLOCK;
    }
    for (ssize_t i = 0; i < count; ++i) {
        const char c = buf[i];
        if (c == 27) {
            if (i + 2 < count && buf[i + 1] == '[') {
                handle_arrow(game, buf[i + 2]);
                i += 2;
            }
            continue;
        }
        handle_key(game, c, quit, restart);
    }
    return true;
}

void write_row(std::string& frame, int cols, int row, const char* text) {
    for (int c = 0; text[c] != '\0' && c < cols; ++c) {
        frame[static_cast<size_t>(row) * cols + c] = text[c];
    }
}

void render(const race::Game* game) {
    int cols = 0;
    int rows = 0;
    terminal_size(&cols, &rows);
    if (cols < 30 || rows < 12) {
        return;
    }

    std::string frame(static_cast<size_t>(cols) * rows, ' ');
    const int track_rows = rows - 3;
    int track_cols = cols / 3;
    if (track_cols < 7) {
        track_cols = 7;
    }
    if (track_cols > 31) {
        track_cols = 31;
    }
    const int track_left = (cols - track_cols) / 2;
    const double half_width = game->track.width / 2.0;
    const double half_range = game->track.curve_amplitude + half_width;

    const auto world_col = [&](double world_x) {
        const double unit = (world_x + half_range) / (2.0 * half_range);
        return track_left + static_cast<int>(unit * (track_cols - 1) + 0.5);
    };
    const auto progress_for_row = [&](int r) {
        double p = 1.0 - static_cast<double>(r - 1) / (track_rows - 2);
        if (p < 0.0) {
            p = 0.0;
        }
        if (p > 1.0) {
            p = 1.0;
        }
        return p;
    };
    const auto put = [&](int r, int c, char token) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            frame[static_cast<size_t>(r) * cols + c] = token;
        }
    };

    for (int r = 0; r < track_rows; ++r) {
        const double center = race::track_center(game->track, progress_for_row(r) * game->track.length);
        put(r, world_col(center - half_width), '|');
        put(r, world_col(center + half_width), '|');
    }
    {
        const double center = race::track_center(game->track, game->track.length);
        const int left = world_col(center - half_width);
        const int right = world_col(center + half_width);
        for (int c = left; c <= right; ++c) {
            put(0, c, '=');
        }
    }

    const auto draw_car = [&](const race::Car* car, char token) {
        const double progress = race::car_progress(car, game->track);
        int r = 1 + static_cast<int>((1.0 - progress) * (track_rows - 2));
        if (r < 1) {
            r = 1;
        }
        if (r > track_rows - 1) {
            r = track_rows - 1;
        }
        put(r, world_col(car->offset), token);
    };
    draw_car(&game->cpu, 'C');
    draw_car(&game->player, 'P');

    char hud[128];
    std::snprintf(hud, sizeof hud, "P %3d%% %4.1f u/s   C %3d%% %4.1f u/s",
        static_cast<int>(race::game_player_progress(game) * 100.0), race::game_player_speed(game),
        static_cast<int>(race::game_cpu_progress(game) * 100.0), race::game_cpu_speed(game));
    write_row(frame, cols, rows - 3, hud);
    write_row(frame, cols, rows - 2, "W/Up accelerate  S/Down brake  A,D/Left,Right steer  R restart  Q quit");

    const char* status = "Go!";
    if (game->status == race::status_player_wins) {
        status = "Player wins! Press R to restart or Q to quit.";
    } else if (game->status == race::status_cpu_wins) {
        status = "CPU wins! Press R to restart or Q to quit.";
    }
    write_row(frame, cols, rows - 1, status);

    std::string out = "\033[H";
    for (int r = 0; r < rows; ++r) {
        out.append(frame, static_cast<size_t>(r) * cols, cols);
        if (r + 1 < rows) {
            out += '\n';
        }
    }
    std::fwrite(out.data(), 1, out.size(), stdout);
    std::fflush(stdout);
}

}

int main() {
    Terminal terminal;
    if (!terminal.begin()) {
        std::fprintf(stderr, "Race needs an interactive terminal (TTY).\n");
        return 1;
    }

    race::Game game = race::make_game();
    using clock = std::chrono::steady_clock;
    auto last = clock::now();
    bool quit = false;

    while (!quit) {
        bool restart = false;
        if (!poll_input(&game, &quit, &restart)) {
            break;
        }
        if (restart) {
            race::game_reset(&game);
        }

        const auto now = clock::now();
        double dt = std::chrono::duration<double>(now - last).count();
        last = now;
        if (dt > 0.05) {
            dt = 0.05;
        }
        race::game_update(&game, dt);
        render(&game);
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    return 0;
}
