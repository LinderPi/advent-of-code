#include "aoc.h"

#include <set>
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

  // search trees
  std::vector<std::pair<int, int>> trees;
  for (auto y = 0U; y < map.size(); ++y)
    for (auto x = 0U; x < map.at(y).size(); ++x)
      if (map.at(y).at(x) == TREE)
        trees.push_back({x, y});

  // search squares
  std::set<std::set<std::pair<int, int>>> squares;
  for (auto origin : trees) {
    for (auto destination : trees) {
      if (origin.first >= destination.first &&
          origin.second >= destination.second)
        continue;

      const auto distanceX = destination.first - origin.first;
      const auto distanceY = destination.second - origin.second;

      const auto x1 = origin.first - distanceY;
      const auto y1 = origin.second + distanceX;
      const auto x2 = origin.first + distanceX - distanceY;
      const auto y2 = origin.second + distanceX + distanceY;

      if (y1 < 0 || y1 >= (int)map.size() || x1 < 0 ||
          x1 >= (int)map.at(y1).size() || y2 < 0 || y2 >= (int)map.size() ||
          x2 < 0 || x2 >= (int)map.at(y2).size())
        continue;

      if (map.at(y1).at(x1) == TREE && map.at(y2).at(x2) == TREE) {
        std::set<std::pair<int, int>> square{
            {{origin.first, origin.second},
             {destination.first, destination.second},
             {x1, y1},
             {x2, y2}}};
        squares.insert(square);
      }
    }
  }

  std::println("Result = {} squares", squares.size());
}
