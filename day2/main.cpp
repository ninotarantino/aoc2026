#include <algorithm>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <ranges>
#include <unordered_map>
#include <vector>

namespace {

/**
 * Directory containing this source file, used as the base path for input files.
 */
const auto input_path = std::filesystem::path(__FILE__).parent_path();

/**
 * Robot waypoints and possible positions
 */
enum RobotPosition : std::int8_t { R = 0, O, Y, G, B, V, NumPositions };

/**
 * Read puzzle input contents
 * @param[in] filepath File path to read
 * @return Robot instructions
 */
std::vector<RobotPosition> read_instructions(const std::filesystem::path& filepath) {
    std::ifstream file(filepath);
    std::string line;
    std::vector<RobotPosition> instructions;
    static const std::unordered_map<char, RobotPosition> position_map {
        {'r', RobotPosition::R},
        {'o', RobotPosition::O},
        {'y', RobotPosition::Y},
        {'g', RobotPosition::G},
        {'b', RobotPosition::B},
        {'v', RobotPosition::V},
    };
    while (std::getline(file, line)) {
        std::ranges::transform(line, std::back_inserter(instructions), [&](const char c) {
            return position_map.at(c);
        });
    }
    return instructions;
}

unsigned long calculate_distance_traveled(const std::vector<RobotPosition>& instructions) {
    RobotPosition position = RobotPosition::R;
    unsigned long total_distance = 0;
    for (const auto instruction : instructions) {
        int delta;
        if (instruction > position) {
            delta = instruction - position;
        } else if (instruction < position) {
            delta = RobotPosition::NumPositions + (instruction - position);
        } else {
            delta = RobotPosition::NumPositions;
        }
        position = instruction;
        total_distance += delta;
    }
    return total_distance;
}

/**
 * Solve part 1
 */
void part1() {
    const auto example_input = input_path / "example_input.txt";
    const auto example_instructions = read_instructions(example_input);
    assert(calculate_distance_traveled(example_instructions) == 30);

    const auto input = input_path / "input.txt";
    const auto instructions = read_instructions(input);
    assert(calculate_distance_traveled(instructions) == 3914);
}

} // namespace

int main() {
    part1();
}