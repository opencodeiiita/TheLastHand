#include "game_data.hpp"
#include "game_state.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static void Check(bool condition, const std::string &message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int main() {
    try {
        std::vector<std::string> errors;
        const GameData data = LoadGameData("data", errors);

        for (const auto &error : errors) {
            std::cerr << error << '\n';
        }

        Check(errors.empty(), "Game data contains validation errors");
        Check(!data.runs.empty(), "No runs were loaded");

        const GameState state(data, data.runs.front(), 42);

        Check(state.phase == Phase::Ready,
              "Initial game phase must be Ready");

        std::cout << "Smoke test passed\n";
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "Smoke test failed: " << error.what() << '\n';
        return 1;
    }
}
