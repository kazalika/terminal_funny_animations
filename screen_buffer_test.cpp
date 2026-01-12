#include "screen_buffer.hpp"
#include <thread>

int main() {
    auto& screen = screen_layer::ScreenBuffer::getInstance();

    screen.update(10, 10, 'T', {255, 0, 100, -1});

    std::string str = "█████████████████████████ Привет мир! 你好世界! 🌍";
    std::u32string str32 = screen.to_utf32(str);
    std::vector<screen_layer::RGBColor> gradient(str32.size());

    for (int i = 0; i < gradient.size(); ++i) {
        gradient[i] = {
            .r = ((255 - 10 * i) % 255 + 255) % 255,
            .g = (10 * i) % 255,
            .b = 10,
            .code = -1,
        };
    }


    screen.write(12, 15, str32, gradient);

    screen.render();
    std::this_thread::sleep_for(std::chrono::seconds(5));

}
