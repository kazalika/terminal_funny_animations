#include "screen_buffer.hpp"
#include "terminal.hpp"

#include <iostream>
#include <variant>

namespace screen_layer {

bool RGBColor::operator==(const RGBColor& other) const {
    return std::tie(r, g, b) == std::tie(other.r, other.g, other.b);
}
bool RGBColor::operator!=(const RGBColor& other) const {
    return !(*this == other);
}

bool operator==(const Color& a, const Color& b) {
    if (a.index() != b.index()) {
        return false;
    }
    if (std::holds_alternative<RGBColor>(a)) {
        return std::get<RGBColor>(a) == std::get<RGBColor>(b);
    } else {
        return std::get<AnsiColor>(a) == std::get<AnsiColor>(b);
    }
}

Frame::Frame(int heigth, int width, Color default_color, Color default_bg_color) {
    buffer.resize(heigth, std::u32string(width, ' '));
    colors.resize(heigth, std::vector<Color>(width, default_color));
    bg_colors.resize(heigth, std::vector<Color>(width, default_bg_color));
}

bool Frame::operator==(const Frame& other) const {
    if (buffer.size() != other.buffer.size()) {
        return false;
    }
    if (!buffer.empty() && buffer[0].size() != other.buffer[0].size()) {
        return false;
    }
    for (size_t i = 0; i != buffer.size(); ++i) {
        for (size_t j = 0; j != buffer[i].size(); ++j) {
            if (buffer[i][j] != other.buffer[i][j] || colors[i][j] != other.colors[i][j] || bg_colors[i][j] != other.bg_colors[i][j]) {
                return false;
            }
        }
    }
    return true;
}

ScreenBuffer::ScreenBuffer() : term(terminal_layer::Terminal::getInstance()) {
    if (term.supports_truecolor()) {
        default_color = RGBColor{200, 200, 200};
        default_bg_color = RGBColor{0, 0, 0};
    } else {
        default_color = AnsiColor(terminal_layer::Colors::WHITE);
        default_bg_color = AnsiColor(terminal_layer::Colors::BG_BLACK);
    }
    default_char = L' ';

    term.get_size(width, heigth);
    frame = Frame(heigth, width, default_color, default_bg_color);

    changed_since_last_render = false;
}

ScreenBuffer::~ScreenBuffer() {
}

void ScreenBuffer::get_size(int& w, int& h) {
    std::lock_guard lock(mtx);
    w = width;
    h = heigth;
}

Color ScreenBuffer::get_default_color() {
    std::lock_guard lock(mtx);
    return default_color;
}
Color ScreenBuffer::get_default_bg_color() {
    std::lock_guard lock(mtx);
    return default_bg_color;
}
char32_t ScreenBuffer::get_default_char() {
    std::lock_guard lock(mtx);
    return default_char;
}

void ScreenBuffer::render() {
    std::lock_guard lock(mtx);
    if (!changed_since_last_render) {
        return;
    }
    // term.clear();
    term.reset_styles();
    for (size_t i = 0; i != frame.buffer.size(); ++i) {
        for (size_t j = 0; j != frame.buffer[i].size(); ++j) {
            term.set_cursor(i + 1, j + 1);
            const Color& col = frame.colors[i][j];
            if (std::holds_alternative<RGBColor>(col)) {
                const RGBColor& rgb_col = std::get<RGBColor>(col);
                if (rgb_col.r != -1 && rgb_col.g != -1 && rgb_col.b != -1) {
                    term.set_color(rgb_col.r, rgb_col.g, rgb_col.b);
                }
            } else if (std::holds_alternative<AnsiColor>(col)) {
                AnsiColor ansi_col = std::get<AnsiColor>(col);
                if (ansi_col != -1) {
                    term.set_color_ansi(ansi_col);
                }
            }

            const Color& bg_col = frame.bg_colors[i][j];
            if (std::holds_alternative<RGBColor>(bg_col)) {
                const RGBColor& rgb_col = std::get<RGBColor>(bg_col);
                if (rgb_col.r != -1 && rgb_col.g != -1 && rgb_col.b != -1) {
                    term.set_bg_color(rgb_col.r, rgb_col.g, rgb_col.b);
                }
            } else if (std::holds_alternative<AnsiColor>(bg_col)) {
                AnsiColor ansi_col = std::get<AnsiColor>(bg_col);
                if (ansi_col != -1) {
                    term.set_bg_color_ansi(ansi_col);
                }
            }

            std::string utf8_char = utf8_conv.to_bytes(frame.buffer[i][j]);
            std::cout << utf8_char;
        }
    }
    term.reset_styles();
    std::cout.flush();
}

void ScreenBuffer::update_bg_color(size_t row, size_t i, Color bg_col) {
    std::lock_guard lock(mtx);
    if (frame.bg_colors[row][i] == bg_col) {
        return;
    }
    frame.bg_colors[row][i] = bg_col;
    changed_since_last_render = true;
}

void ScreenBuffer::update_color(size_t row, size_t i, Color col) {
    std::lock_guard lock(mtx);
    if (frame.colors[row][i] == col) {
        return;
    }
    frame.colors[row][i] = col;
    changed_since_last_render = true;
}

void ScreenBuffer::update(size_t row, size_t i, char32_t ch, Color col, Color bg_col) {
    std::lock_guard lock(mtx);
    if (frame.buffer[row][i] == ch && frame.colors[row][i] == col && frame.bg_colors[row][i] == bg_col) {
        return;
    }
    frame.buffer[row][i] = ch;
    frame.colors[row][i] = col;
    frame.bg_colors[row][i] = bg_col;
    changed_since_last_render = true;
}

void ScreenBuffer::update(size_t row, size_t i, char32_t ch, Color col) {
    std::lock_guard lock(mtx);
    if (frame.buffer[row][i] == ch && frame.colors[row][i] == col) {
        return;
    }
    frame.buffer[row][i] = ch;
    frame.colors[row][i] = col;
    changed_since_last_render = true;
}

void ScreenBuffer::write(size_t row, size_t i, std::u32string str, std::vector<Color> cols) {
    int w, h;
    term.get_size(w, h);
    for (size_t idx = 0; idx < str.size() && i + idx < w; ++idx) {
        update(row, i + idx, str[idx], cols[idx]);
    }
}
std::string ScreenBuffer::to_utf8(char32_t ch) {
    return utf8_conv.to_bytes(ch);
}

std::string ScreenBuffer::to_utf8(const std::u32string& str) {
    return utf8_conv.to_bytes(str);
}

std::u32string ScreenBuffer::to_utf32(const std::string& str) {
    return utf8_conv.from_bytes(str);
}

}

