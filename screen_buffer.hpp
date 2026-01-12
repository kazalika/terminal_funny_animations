#pragma once

#include "terminal.hpp"

#include <vector>
#include <string>
#include <codecvt>
#include <locale>
#include <inttypes.h>
#include <variant>
#include <mutex>

namespace screen_layer {

struct RGBColor {
    int r = -1, g = -1, b = -1;

    bool operator==(const RGBColor& other) const;
    bool operator!=(const RGBColor& other) const;
};

using AnsiColor = int;

using Color = std::variant<RGBColor, AnsiColor>;

bool operator==(const Color& a, const Color& b);

struct Frame {
    std::vector<std::u32string> buffer;
    std::vector<std::vector<Color>> colors, bg_colors;

    Frame() = default;
    Frame(int height, int width, Color default_color, Color default_bg_color);

    bool operator==(const Frame& other) const;
};

class ScreenBuffer {
private:
    terminal_layer::Terminal& term;
    Frame frame;
    int width, heigth;
    bool changed_since_last_render;
    Color default_color, default_bg_color;
    char32_t default_char;

    std::mutex mtx;

    std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> utf8_conv;

    ScreenBuffer();
    ~ScreenBuffer();

    ScreenBuffer(const ScreenBuffer&) = delete;
    ScreenBuffer& operator=(const ScreenBuffer&) = delete;
    ScreenBuffer(ScreenBuffer&&) = delete;
    ScreenBuffer& operator=(ScreenBuffer&) = delete;
public:

    static ScreenBuffer& getInstance() {
        static ScreenBuffer instance;
        return instance;
    }

    void get_size(int& width, int& height);
    Color get_default_color() ;
    Color get_default_bg_color();
    char32_t get_default_char();

    void render();
    void update_bg_color(size_t row, size_t i, Color bg_col);
    void update_color(size_t row, size_t i, Color col);
    void update(size_t row, size_t i, char32_t ch, Color col);
    void update(size_t row, size_t i, char32_t ch, Color col, Color bg_col);

    void write(size_t row, size_t i, std::u32string str, std::vector<Color> cols);

    std::string to_utf8(char32_t ch);
    std::string to_utf8(const std::u32string& str);
    std::u32string to_utf32(const std::string& str);
};

}

