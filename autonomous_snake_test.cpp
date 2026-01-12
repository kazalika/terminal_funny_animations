#include "autonomous_snake.hpp"
#include "gradient_generator.hpp"

#include <chrono>
#include <thread>

void infiniteSnake() {
    beauty::GradientGenerator grad;
    animations::AutonomousSnake snake(10, 40);

    while (true) {
        snake.do_step(grad.next());
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}

int main() {

    std::thread t1(infiniteSnake);

    beauty::GradientGenerator grad;
    animations::FiniteAutonomousSnake snake2(20, 40, 100);

    while (true) {
        snake2.do_step(grad.next());
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

