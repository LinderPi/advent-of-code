#include "aoc.h"

#include <algorithm>
#include <cstdio>
#include <print>

int main(int argc, char **argv) {
  auto input = aoc::read_input(argc, argv);

  const std::string path{"roygbv"};

  std::sort(input.begin(), input.end(), [&path](const auto &a, const auto &b) {
    const auto indexA = path.find_first_of(a);
    const auto indexB = path.find_first_of(b);
    if (indexA == 0)
      return indexB != 0;
    if (indexB == 0)
      return false;
    return indexA > indexB;
  });

  std::println("{}", input);

  unsigned int total{0};
  size_t origin{0};

  for (const auto &waypoint : input) {
    const auto destination = path.find_first_of(waypoint);

    if (destination == std::string::npos)
      continue;

    unsigned int travel;
    if (static_cast<int>(destination) - static_cast<int>(origin) <= 0)
      travel = path.size() + destination - origin;
    else
      travel = destination - origin;

    // std::println("From {} to {} = {}", origin, destination, travel);

    total += travel;
    origin = destination;
  }

  std::println("Result = {}", total);
}
