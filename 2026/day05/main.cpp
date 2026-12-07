#include "aoc.h"

#include <functional>
#include <ios>
#include <numeric>
#include <print>
#include <set>
#include <sstream>
#include <string>

using MicrowaveFunction = std::function<unsigned int(unsigned int)>;

unsigned int oct(unsigned int a) {
  std::ostringstream os;
  os << std::oct << a;
  return std::stoi(os.str());
}

unsigned int bksp(unsigned int a) {
  std::ostringstream os;
  os << a;
  const auto string{os.str()};
  if (string.length() <= 1)
    return 0;
  return std::stoi(string.substr(0, string.length() - 1));
}

auto extractButtons(const std::string &input) -> std::vector<std::string> {
  std::vector<std::string> buttons;

  for (auto i = input.begin(); i < input.end(); ++i) {
    if (*i == '[') {
      for (auto j = i; j < input.end(); ++j) {
        if (*j == ']') {
          const std::string button{i + 1, j};
          buttons.push_back(button);
          break;
        }
      }
    }
  }

  return buttons;
}

auto extractFunctions(const std::vector<std::string> &buttons)
    -> std::vector<MicrowaveFunction> {
  std::vector<MicrowaveFunction> functions;

  for (const auto &button : buttons) {
    if (button.starts_with('*')) {
      unsigned int factor = std::stoi(button.substr(1, 1));
      functions.push_back(
          [factor](unsigned int a) -> unsigned int { return a * factor; });
    } else if (button.starts_with('/')) {
      unsigned int divisor = std::stoi(button.substr(1, 1));
      functions.push_back(
          [divisor](unsigned int a) -> unsigned int { return a / divisor; });
    } else if (button.starts_with("oct")) {
      functions.push_back(oct);
    } else if (button.starts_with("bksp")) {
      functions.push_back(bksp);
    } else if (button.contains("->")) {
      const auto from = button.at(0);
      const auto to = button.at(3);
      functions.push_back([from, to](unsigned int a) -> unsigned int {
        std::ostringstream os;
        os << a;
        auto string{os.str()};
        for (auto &character : string) {
          if (character == from) {
            character = to;
          }
        }
        return std::stoi(string);
      });
    } else {
      unsigned int number = std::stoi(button.substr(0, 1));
      functions.push_back([number](unsigned int a) -> unsigned int {
        if (a == 0)
          return number;
        std::ostringstream os;
        os << a << number;
        return std::stoi(os.str());
      });
    }
  }

  return functions;
}

void pushButtons(const std::vector<MicrowaveFunction> &functions,
             std::set<unsigned int> &results, const unsigned int startValue) {
  for (const auto &function : functions) {
    const auto newStartValue = function(startValue);
    if (results.contains(newStartValue) || newStartValue > 9999U)
      continue;
    results.insert(newStartValue);
    pushButtons(functions, results, newStartValue);
  }
}

int main(int argc, char **argv) {
  const auto input = aoc::read_input(argc, argv);

  const auto buttons = extractButtons(input);
  const auto functions = extractFunctions(buttons);
  std::set<unsigned int> results;
  pushButtons(functions, results, 0U);

  std::println("Result = {}",
               std::accumulate(results.cbegin(), results.cend(), 0U));
}
