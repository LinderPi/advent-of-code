#include "aoc.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <string>

unsigned int podiumProduct(
    const std::vector<std::pair<unsigned int, unsigned int>> &sortedList) {
  unsigned int result{1};

  for (auto i = 0U; i < 3U; ++i) {
    const auto number = sortedList.at(i).first;
    std::cout << number << " appeared " << sortedList.at(i).second << " time(s)"
              << std::endl;
    result *= number;
  }

  return result;
}

int main(int argc, char **argv) {
  const auto input = aoc::read_input(argc, argv);
  const auto lines = aoc::lines(input);

  std::map<unsigned int, unsigned int> map;
  for (auto i = lines.begin(); i < lines.end(); ++i) {
    const auto index = std::stoi(*i);
    ++map[index];
  }

  std::vector<std::pair<unsigned int, unsigned int>> list{map.begin(),
                                                          map.end()};

  std::sort(list.begin(), list.end(),
            [](auto a, auto b) { return a.second > b.second; });
  const auto topProduct = podiumProduct(list);
  std::cout << std::endl << "Result = " << topProduct << std::endl << std::endl;

  std::sort(list.begin(), list.end(),
            [](auto a, auto b) { return a.second < b.second; });
  const auto flopProduct = podiumProduct(list);
  std::cout << std::endl << "Result = " << flopProduct << std::endl;
}
