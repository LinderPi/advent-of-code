#include "aoc.h"

#include <cmath>
#include <print>
#include <set>

constexpr auto PLACEHOLDER = '?';

bool compareCommands(std::string &command1, const std::string &command2) {
  if (command2.length() > command1.length())
    return false;

  for (size_t i = 0; i < command2.length(); ++i) {
    if (command2.at(i) == PLACEHOLDER)
      continue;
    if (command1.at(i) == PLACEHOLDER)
      command1.at(i) = command2.at(i);
    if (command1.at(i) != command2.at(i))
      return false;
  }

  return true;
}

unsigned int minimalCommands(const std::string &barcode) {
  std::set<char> characters;

  for (auto character : barcode) {
    if (character == PLACEHOLDER)
      continue;
    characters.insert(character);
  }

  unsigned int nCommands = !characters.empty() ? characters.size() : 1;
  for (; nCommands < barcode.length(); ++nCommands) {
    auto command = barcode.substr(0, nCommands);

    const auto nTests = std::ceil(barcode.length() / nCommands);

    bool success;
    for (auto test = 0; test < nTests; ++test) {
      success = false;
      const auto substring = barcode.substr(nCommands * (test + 1), nCommands);

      if (!compareCommands(command, substring))
        break;

      success = true;
    }

    if (success)
      break;
  }

  return nCommands;
}

int main(int argc, char **argv) {
  const auto input = aoc::read_input(argc, argv);
  const auto lines = aoc::lines(input);

  unsigned int nCommands = 0;
  for (const auto &line : lines) {
    nCommands += minimalCommands(line);
  }

  std::println("Result = {}", nCommands);
}
