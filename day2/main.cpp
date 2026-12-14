#include <algorithm>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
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

/**
 * Calculate the total distance the robot travels
 * @param[in] instructions Robot instructions
 * @return
 */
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
 * Edit the robot's instructions to maximize the distance it will travel
 *
 * Optimal travel path:
 *      R -> R (6). After all R instructions placed at front of vector:
 *          R -> V (5)
 *      V -> V (6) for remaining V
 *          V -> B (5)
 *      etc. until we reach G. Then place all G at the end.
 *
 *  So the final vector should look like:
 *      RVBGYO
 *  which is just the original sequence of positions reversed, but with all Rs at the beginning.
 *
 * @param[in,out] instructions
 */
void maximize_travel_distance(std::vector<RobotPosition>& instructions) {
    std::ranges::sort(instructions, std::greater {});
    std::ranges::rotate(instructions, std::ranges::find(instructions, RobotPosition::R));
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

/**
 * Solve part 2
 */
void part2() {
    std::vector<RobotPosition> example_instructions {
        G, R, O, O, V, Y, Y, O, Y, O // Expected distance: 55
    };
    maximize_travel_distance(example_instructions);
    assert(calculate_distance_traveled(example_instructions) == 55);

    const auto input = input_path / "input.txt";
    auto instructions = read_instructions(input);
    maximize_travel_distance(instructions);
    assert(calculate_distance_traveled(instructions) == 6451);
}

} // namespace

int main() {
    part1();
    part2();
}