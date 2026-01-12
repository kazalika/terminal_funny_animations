#pragma once

namespace terminal_layer {

namespace Colors {

// Текст (30-37, 90-97)
static const int BLACK = 30;
static const int RED = 31;
static const int GREEN = 32;
static const int YELLOW = 33;
static const int BLUE = 34;
static const int MAGENTA = 35;
static const int CYAN = 36;
static const int WHITE = 37;
static const int BRIGHT_BLACK = 90;
static const int BRIGHT_RED = 91;
static const int BRIGHT_GREEN = 92;
static const int BRIGHT_YELLOW = 93;
static const int BRIGHT_BLUE = 94;
static const int BRIGHT_MAGENTA = 95;
static const int BRIGHT_CYAN = 96;
static const int BRIGHT_WHITE = 97;

// Фон (40-47, 100-107)
static const int BG_BLACK = 40;
static const int BG_RED = 41;
static const int BG_GREEN = 42;
static const int BG_YELLOW = 43;
static const int BG_BLUE = 44;
static const int BG_MAGENTA = 45;
static const int BG_CYAN = 46;
static const int BG_WHITE = 47;
static const int BG_BRIGHT_BLACK = 100;
static const int BG_BRIGHT_RED = 101;
static const int BG_BRIGHT_GREEN = 102;
static const int BG_BRIGHT_YELLOW = 103;
static const int BG_BRIGHT_BLUE = 104;
static const int BG_BRIGHT_MAGENTA = 105;
static const int BG_BRIGHT_CYAN = 106;
static const int BG_BRIGHT_WHITE = 107;

// Стили
static const int BOLD = 1;
static const int DIM = 2;
static const int ITALIC = 3;
static const int UNDERLINE = 4;
static const int BLINK = 5;
static const int REVERSE = 7;

}

class Terminal {
private:
    int width, height;
    bool cursor_visible;
    bool alt_buffer_enabled;

    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;
    Terminal(Terminal&&) = delete;
    Terminal& operator=(Terminal&&) = delete;
public:
    static Terminal& getInstance() {
        static Terminal instance;
        return instance;
    }

    void clear();
    void hide_cursor();
    void show_cursor();
    void set_cursor(int x, int y);
    void get_size(int& w, int& h);
    void reset_styles();

    void set_color(int r, int g, int b);
    void set_color_ansi(int code);

    void set_bg_color(int r, int g, int b);
    void set_bg_color_ansi(int code);

    bool supports_truecolor();

    void enable_alt_buffer();
    void disable_alt_buffer();
    void clear_scrollback();
};

}

