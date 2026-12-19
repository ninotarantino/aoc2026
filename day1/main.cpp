#include <algorithm>
#include <cassert>
#include <charconv>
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
 * Read puzzle input contents and sort by ID frequency
 * @param[in] filepath File path to read
 * @return Apparatus IDs
 */
std::vector<unsigned long> read_ids(const std::filesystem::path& filepath) {
    std::ifstream file(filepath);
    std::string line;
    std::vector<unsigned long> ids;
    while (std::getline(file, line)) {
        unsigned long id;
        const auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), id);
        if (ec == std::errc()) {
            ids.push_back(id);
        }
    }

    std::unordered_map<unsigned long, unsigned long> id_frequencies;
    for (const auto id : ids) {
        id_frequencies[id]++;
    }
    std::ranges::sort(ids, [&id_frequencies](const unsigned long lhs, const unsigned long rhs) {
        if (id_frequencies[lhs] == id_frequencies[rhs]) {
            return lhs < rhs;
        }
        return id_frequencies[lhs] > id_frequencies[rhs];
    });
    const auto [new_end, old_end] = std::ranges::unique(ids);
    ids.erase(new_end, old_end);

    return ids;
}

/**
 * Solve part 1
 * @param[in] ids IDs sorted from most to least common
 */
unsigned long solve_part1(const std::vector<unsigned long>& ids) {
    const auto top3_common = ids | std::views::take(3);
    return std::accumulate(
        top3_common.begin(), top3_common.end(), 1UL, std::multiplies<unsigned long> {}
    );
}

/**
 * Solve part 2
 * @param[in] ids IDs sorted from most to least common
 */
unsigned long solve_part2(const std::vector<unsigned long>& ids) {
    const auto top3_common = ids | std::views::reverse | std::views::take(3);
    return std::accumulate(
        top3_common.begin(), top3_common.end(), 1UL, std::multiplies<unsigned long> {}
    );
}

/**
 * Solve the example and real part 1 problem
 */
void part1() {
    const auto example_input = input_path / "example_input.txt";
    const auto example_ids = read_ids(example_input);
    assert(solve_part1(example_ids) == 186276);

    const auto real_input = input_path / "input.txt";
    const auto real_ids = read_ids(real_input);
    assert(solve_part1(real_ids) == 59343240);
}

/**
 * Solve the example and real part 2 problem
 */
void part2() {
    const auto example_input = input_path / "example_input.txt";
    const auto example_ids = read_ids(example_input);
    assert(solve_part2(example_ids) == 193050);

    const auto real_input = input_path / "input.txt";
    const auto real_ids = read_ids(real_input);
    assert(solve_part2(real_ids) == 305154080);
}

} // namespace

int main() {
    part1();
    part2();
}
