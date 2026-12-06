#pragma once

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace aoc {

/** Reads argv[1] if given, otherwise <day dir>/input.txt */
inline std::string read_input(int argc, char **argv) {
  std::string path = argc > 1 ? argv[1] : std::string{AOC_DIR} + "/input.txt";
  std::ifstream f{path};
  if (!f) {
    std::cerr << "Cannot open " << path << '\n';
    std::exit(1);
  }
  return {std::istreambuf_iterator<char>(f), {}};
}

inline std::string line(const std::string &s) {
  std::string out;
  std::istringstream is{s};
  for (std::string l; std::getline(is, l);)
    out.append(std::move(l));
  return out;
}

inline std::vector<std::string> lines(const std::string &s) {
  std::vector<std::string> out;
  std::istringstream is{s};
  for (std::string l; std::getline(is, l);)
    out.push_back(std::move(l));
  return out;
}

} // namespace aoc
