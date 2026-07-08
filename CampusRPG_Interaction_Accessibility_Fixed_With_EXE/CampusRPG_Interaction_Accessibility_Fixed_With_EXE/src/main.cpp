#include "campus/GameApp.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        campus::GameApp app;
        return app.run();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }
}
