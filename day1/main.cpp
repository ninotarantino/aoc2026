#include <algorithm>
#include <cassert>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <ranges>
#include <unordered_map>
#include <vector>

namespace {

/**
 * Read puzzle input contents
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
    return ids;
}

/**
 * Solve part 1
 * @param[in,out] ids All IDs
 */
unsigned long solve_part1(std::vector<unsigned long>& ids) {
    // Count element frequencies.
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
    const auto top3_common = ids | std::views::take(3);
    return std::accumulate(
        top3_common.begin(), top3_common.end(), 1UL, std::multiplies<unsigned long> {}
    );
}

/**
 * Solve part 1
 */
void part1() {
    const auto example_input = std::filesystem::path(__FILE__).parent_path() / "example_input.txt";
    auto example_ids = read_ids(example_input);
    assert(solve_part1(example_ids) == 186276);

    const auto real_input = std::filesystem::path(__FILE__).parent_path() / "input.txt";
    auto real_ids = read_ids(real_input);
    const auto solution = solve_part1(real_ids);
    assert(solution == 59343240);
}

} // namespace

int main() {
    part1();
}