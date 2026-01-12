#include "terminal.hpp"

#include <asm-generic/ioctls.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <iostream>
#include <string.h>
#include <algorithm>

namespace terminal_layer {

Terminal::Terminal() {
    // enable_alt_buffer();
    get_size(width, height);
    hide_cursor();
    clear();
}

Terminal::~Terminal() {
    set_cursor(1, 1);
    show_cursor();
    reset_styles();
    if (alt_buffer_enabled) {
        disable_alt_buffer();
    }
}

void Terminal::clear() {
    std::cout << "\033[2J\033[3J\033[H";
}

void Terminal::hide_cursor() {
    std::cout << "\033[?25l";
    cursor_visible = false;
}

void Terminal::show_cursor() {
    std::cout << "\033[?25h";
    cursor_visible = true;
}

void Terminal::set_cursor(int x, int y) {
    std::cout << "\033[" << x << ";" << y << "H";
}

void Terminal::get_size(int& w, int& h) {
    struct winsize ws;
    int e = ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
    if (e == -1 || ws.ws_col == 0) {
        w = 80;
        h = 24;
        return;
    }
    h = ws.ws_row;
    w = ws.ws_col;

    return;
}

void Terminal::reset_styles() {
    std::cout << "\033[0m";
}

void Terminal::set_color(int r, int g, int b) {
    r = std::clamp(r, 0, 255);
    g = std::clamp(g, 0, 255);
    b = std::clamp(b, 0, 255);

    std::cout << "\033[38;2;" << r << ";" << g << ";" << b << "m";
}

void Terminal::set_color_ansi(int code) {
    std::cout << "\033[" << code << "m";
}


void Terminal::set_bg_color(int r, int g, int b) {
    r = std::clamp(r, 0, 255);
    g = std::clamp(g, 0, 255);
    b = std::clamp(b, 0, 255);

    std::cout << "\033[48;2;" << r << ";" << g << ";" << b << "m";
}


void Terminal::set_bg_color_ansi(int code) {
    std::cout << "\033[" << code << "m";
}

bool Terminal::supports_truecolor() {
    const char* colorterm = std::getenv("COLORTERM");
    return colorterm && (strstr(colorterm, "truecolor") || strstr(colorterm, "24bit"));
}

void Terminal::enable_alt_buffer() {
    std::cout << "\033[?1049h"; // Alt buffer
    std::cout << "\033[?47h";   // Save state
    alt_buffer_enabled = true;
}
void Terminal::disable_alt_buffer() {
    std::cout << "\033[?1049l";
    std::cout << "\033[?47l";
    alt_buffer_enabled = false;
}

void Terminal::clear_scrollback() {
    std::cout << "\033[3J";
}

}

