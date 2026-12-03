#include "aoc.h"

#include <vector>

constexpr auto TREE = '#';

using CharArray = std::vector<std::vector<char>>;

int main(int argc, char **argv) {
  const auto input = aoc::read_input(argc, argv);

  // populate array
  CharArray map(1, std::vector<char>(0));
  for (const auto character : input) {
    if (character == '\n') {
      map.emplace_back();
      continue;
    }
    map.back().push_back(character);
  }
  map.pop_back();

  // search squares
  auto nSquares = 0U;
  for (auto y = 0U; y < map.size(); ++y) {
    for (auto x = 0U; x < map.at(y).size(); ++x) {
      if (map.at(y).at(x) == TREE) {
        auto distanceX = 0U, distanceY = 0U;
        auto searchX = 0U, searchY = 0U;

        // next tree in horizontal direction
        for (searchX = x + 1; searchX < map.at(y).size(); ++searchX) {
          if (map.at(y).at(searchX) == TREE) {
            distanceX = searchX - x;

            if (distanceX == 0)
              continue;

            // next tree in vertical direction
            for (searchY = y + 1; searchY < map.size(); ++searchY) {
              if (map.at(searchY).at(x) == TREE) {
                distanceY = searchY - y;

                if (distanceX != distanceY)
                  continue;

                // check last tree in square
                if (searchX < map.at(y).size() && searchY < map.size() &&
                    map.at(searchY).at(searchX) == TREE)
                  ++nSquares;
              }
            }
          }
        }
      }
    }
  }

  std::println("Result = {} squares", nSquares);
}
