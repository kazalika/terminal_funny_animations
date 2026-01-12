#include "screen_buffer.hpp"

#include <deque>

namespace animations {

class AutonomousSnake {
private:
    screen_layer::ScreenBuffer& scr;
    int cur_x, cur_y;
    int prev_dir;
public:
    AutonomousSnake(int start_x, int start_y);

    void do_step(screen_layer::Color col);
};

class FiniteAutonomousSnake {
private:
    screen_layer::ScreenBuffer& scr;
    int cur_x, cur_y;
    int prev_dir;
    size_t length;

    struct Point {
        int x, y;
        screen_layer::Color col;
        char32_t ch;
    };

    std::deque<Point> sn;
public:
    FiniteAutonomousSnake(int start_x, int start_y, size_t max_length);

    void do_step(screen_layer::Color col);
private:
    void draw_whole_snake() const;
};

}

