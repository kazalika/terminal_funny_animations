#include "terminal.hpp"
#include <chrono>
#include <thread>
#include <iostream>


int main() {
    auto& term = terminal_layer::Terminal::getInstance();

    // begin
    term.clear();
    int w, h;
    term.get_size(w, h);
    term.set_cursor(1, 1);

    // body
    term.set_cursor(3, 1);
    term.set_color_ansi(terminal_layer::Colors::RED);
    std::cout << "Красный текст";

    term.set_cursor(4, 1);
    term.set_color_ansi(terminal_layer::Colors::GREEN);
    std::cout << "Зеленый текст";

    term.set_cursor(5, 1);
    term.set_color_ansi(terminal_layer::Colors::BRIGHT_CYAN);

    term.reset_styles();

    std::cout.flush();

    if (term.supports_truecolor()) {
        term.set_cursor(7, 1);
        std::cout << "TrueColor поддерживается!";

        // Gradient
        for (int i = 0; i < 50; ++i) {
            term.set_cursor(9, 1 + i);
            int r = 255 - i * 5;
            int g = i * 5;
            int b = 100;
            term.set_color(r, g, b);
            std::cout << "█";
        }
        term.reset_styles();
    }

    std::cout.flush();


    // Animation
    term.set_cursor(12, 1);
    std::cout << "Анимация: ";

    const char * frames = "<([])>";
    for (int i = 0; i < 20; ++i) {
        term.set_cursor(12, 12);
        term.set_color(255 - i * 10, i * 10, 100);
        std::cout << frames[i % 6];
        std::cout.flush();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::this_thread::sleep_for(std::chrono::seconds(5));

    // end
    term.reset_styles();
    term.set_cursor(h, 1);

    return 0;
}
