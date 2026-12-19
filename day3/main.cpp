#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace {

/**
 * Directory containing this source file, used as the base path for input files.
 */
const auto input_path = std::filesystem::path(__FILE__).parent_path();

/**
 * Symbol for a tree
 */
constexpr char TREE = '#';

/**
 * @brief Represents a position in a two-dimensional integer grid.
 *
 * Provides value semantics, equality comparison, and component-wise arithmetic
 * for working with grid positions and offsets.
 */
struct Coordinate {
    int row {}; /**< Row number */
    int col {}; /**< Column number */

    /**
     * Default constructor
     */
    Coordinate() = default;

    /**
     * Construct with a row and column
     * @param[in] row Row number
     * @param[in] col Column number
     */
    Coordinate(const int row, const int col) : row(row), col(col) {}

    /**
     * Construct with a row and column represented as a pair
     * @param[in] coords Row and column
     */
    explicit Coordinate(const std::pair<int, int>& coords)
        : Coordinate(coords.first, coords.second) {}

    /**
     * Copy constructs a coordinate from another coordinate.
     *
     * @param[in] other Coordinate to copy.
     */
    Coordinate(const Coordinate& other) = default;

    /**
     * Move-constructs a coordinate from another coordinate.
     *
     * @param[in] other Coordinate to move from.
     */
    Coordinate(Coordinate&& other) noexcept = default;

    /**
     * Assigns this coordinate from another coordinate.
     * @param[in] other Coordinate to copy from.
     * @return Reference to this coordinate.
     */
    Coordinate& operator=(const Coordinate& other) = default;

    /**
     * Move-assigns this coordinate from another coordinate.
     *
     * @param[in] other Coordinate to move from.
     * @return Reference to this coordinate.
     */
    Coordinate& operator=(Coordinate&& other) noexcept = default;

    /**
     * Compares this coordinate with another coordinate for equality.
     *
     * @param[in] other Coordinate to compare with.
     * @return true if both coordinates have the same row and column values; false otherwise.
     */
    bool operator==(const Coordinate& other) const noexcept {
        return row == other.row && col == other.col;
    }

    /**
     * Compares this coordinate with another coordinate for inequality.
     *
     * @param[in] other Coordinate to compare with.
     * @return true if the coordinates have different row or column values; false otherwise.
     */
    bool operator!=(const Coordinate& other) const noexcept { return !(*this == other); }

    /**
     * Adds another coordinate to this coordinate component-wise.
     *
     * @param[in] other Coordinate whose row and column values are added.
     * @return Coordinate containing the summed row and column values.
     */
    Coordinate operator+(const Coordinate& other) const noexcept {
        return {row + other.row, col + other.col};
    }

    /**
     * Subtracts another coordinate from this coordinate component-wise.
     *
     * @param[in] other Coordinate whose row and column values are subtracted.
     * @return Coordinate containing the difference of the row and column values.
     */
    Coordinate operator-(const Coordinate& other) const noexcept {
        return {row - other.row, col - other.col};
    }
};

/**
 * A forest of trees
 */
class Forest {
public:
    /**
     * Construct by loading a file with forest data
     * @param[in] filepath File to read
     */
    explicit Forest(const std::filesystem::path& filepath);

    /**
     * Count the number of squares formed by trees in this forest
     * @return Number of squares
     */
    [[nodiscard]] unsigned long count_tree_squares() const noexcept;

private:
    std::vector<Coordinate> trees; /**< Coordinates of all trees */
    unsigned long num_rows {}; /**< Number of rows in the forest */
    unsigned long num_cols {}; /**< Number of columns in the forest */
};

Forest::Forest(const std::filesystem::path& filepath) {
    std::ifstream file(filepath);
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        std::size_t pos = line.find(TREE, 0);
        while (pos != std::string::npos) {
            trees.emplace_back(line_number, pos);
            pos = line.find(TREE, pos + 1);
        }
        ++line_number;
    }
    num_rows = line_number;
    num_cols = line.size();
}

unsigned long Forest::count_tree_squares() const noexcept {
    unsigned long num_squares = 0;

    // Iterate over every tree. Trees will be stored from top-left to top-right, top to bottom. So
    // we find all trees to the right of the current tree, then see if there are two other trees
    // which will complete the square.
    for (const auto& tree : trees) {
        if (tree.row == num_rows || tree.col == num_cols) {
            continue;
        }

        // Find trees to the right of the current tree in the same row.
        auto tree_in_row = [&tree](const Coordinate& other) {
            return &other != &tree && other.row == tree.row && other.col > tree.col;
        };
        for (const auto& other_tree : trees | std::views::filter(tree_in_row)) {
            if (other_tree.col > num_rows) {
                // Impossible to make a square.
                continue;
            }

            const int edge_length = other_tree.col - tree.col;
            const std::array corners {
                tree + Coordinate(edge_length, 0), tree + Coordinate(edge_length, edge_length)
            };
            const auto corner_exists = [this](const Coordinate& corner) {
                return std::ranges::find(trees, corner) != trees.end();
            };

            if (std::ranges::all_of(corners, corner_exists)) {
                ++num_squares;
            }
        }
    }
    return num_squares;
}

/**
 * Solve part 1
 */
void part1() {
    const auto input = input_path / "input.txt";
    const Forest forest(input);
    assert(forest.count_tree_squares() == 288);
}

} // namespace

int main() {
    part1();
}
