#pragma once

#include "autonomous_snake.hpp"
#include "screen_buffer.hpp"

#include <algorithm>
#include <iostream>

namespace animations {

namespace {

int dirs_x[] = {1, 0, -1, 0};
int dirs_y[] = {0, 1, 0, -1};

char32_t dir_symbols[4][4] = {
    // Предыдущее направление: ВНИЗ (0)
    {U'│', U'└', U' ', U'┘'},  // Новое: вниз(0), вправо(1), вверх(2), влево(3)
    // Предыдущее направление: ВПРАВО (1)
    {U'┐', U'─', U'┘', U' '},  // Новое: вниз(0), вправо(1), вверх(2), влево(3)
    // Предыдущее направление: ВВЕРХ (2)
    {U' ', U'┌', U'│', U'┐'},  // Новое: вниз(0), вправо(1), вверх(2), влево(3)
    // Предыдущее направление: ВЛЕВО (3)
    {U'┌', U' ', U'└', U'─'}   // Новое: вниз(0), вправо(1), вверх(2), влево(3)
};

void generate_next_coords(int cur_x, int cur_y, int prev_dir, int& next_x, int& next_y, int& new_dir) {
    int idx = 0;
    do {
        idx = rand() % 4;
        next_x = cur_x + dirs_x[idx];
        next_y = cur_y + dirs_y[idx];
    } while ((idx + 2) % 4 == prev_dir);
    new_dir = idx;
}

}

AutonomousSnake::AutonomousSnake(int start_x, int start_y) : scr(screen_layer::ScreenBuffer::getInstance()){
    cur_x = start_x - 1;
    cur_y = start_y - 1;
    prev_dir = 0;
}

void AutonomousSnake::do_step(screen_layer::Color col) {
    int next_x, next_y, new_dir;
    generate_next_coords(cur_x, cur_y, prev_dir, next_x, next_y, new_dir);

    scr.update(cur_x, cur_y, dir_symbols[prev_dir][new_dir], col);
    scr.render();

    int h, w;
    scr.get_size(w, h);

    prev_dir = new_dir;
    cur_x = (next_x + h) % h;
    cur_y = (next_y + w) % w;
}


FiniteAutonomousSnake::FiniteAutonomousSnake(int start_x, int start_y, size_t max_length) : scr(screen_layer::ScreenBuffer::getInstance()) {
    cur_x = start_x - 1;
    cur_y = start_y - 1;
    prev_dir = 0;
    length = max_length;
}

void FiniteAutonomousSnake::do_step(screen_layer::Color col) {
    int next_x, next_y, new_dir;
    generate_next_coords(cur_x, cur_y, prev_dir, next_x, next_y, new_dir);

    if (sn.size() >= length) {
        Point tail = sn.front();
        scr.update(tail.x, tail.y, scr.get_default_char(), scr.get_default_bg_color());
        sn.pop_front();
    }
    char32_t ch = dir_symbols[prev_dir][new_dir];

    sn.push_back({cur_x, cur_y, col, ch});

    int h, w;
    scr.get_size(w, h);

    prev_dir = new_dir;
    cur_x = (next_x + h) % h;
    cur_y = (next_y + w) % w;

    draw_whole_snake();
}

void FiniteAutonomousSnake::draw_whole_snake() const {
    for (const auto& p : sn) {
        scr.update(p.x, p.y, p.ch, p.col);
    }
    scr.render();
}

}

