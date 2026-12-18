#include "aoc.h"

#include <graaflib/graph.h>
#include <graaflib/io/dot.h>
#include <graaflib/types.h>
#include <limits>
#include <print>
#include <queue>
#include <unordered_map>

using graph_type = graaf::undirected_graph<int, int>;

static std::unordered_map<int, graaf::vertex_id_t> vertexLookup;

graaf::vertex_id_t getOrAddVertex(graph_type &graph, int number) {
  if (vertexLookup.contains(number))
    return vertexLookup[number];
  const auto identifier = graph.add_vertex(number);
  vertexLookup[number] = identifier;
  return identifier;
}

void extendGraph(graph_type &graph, const std::string &description) {
  const auto connectorIndex = description.find_first_of('-');

  if (connectorIndex == std::string::npos)
    return;

  const auto originNumber = std::stoi(description.substr(0, connectorIndex));
  const auto origin = getOrAddVertex(graph, originNumber);

  auto destinationsString = description.substr(connectorIndex + 1);
  auto separatorIndex = destinationsString.find_first_of(',');

  while (separatorIndex != std::string::npos) {
    const auto destination = getOrAddVertex(
        graph, std::stoi(destinationsString.substr(0, separatorIndex)));
    graph.add_edge(origin, destination, 1);
    destinationsString = destinationsString.substr(separatorIndex + 1);
    separatorIndex = destinationsString.find_first_of(',', separatorIndex + 1);
  }

  const auto destination = getOrAddVertex(
      graph, std::stoi(destinationsString.substr(separatorIndex + 1)));
  graph.add_edge(origin, destination, 1);
}

size_t computeEccentricity(const graph_type &graph, graaf::vertex_id_t start) {
  size_t maxDistance = 0;
  std::unordered_map<graaf::vertex_id_t, size_t> distance{{start, 0}};
  std::queue<graaf::vertex_id_t> queue;
  queue.push(start);

  while (!queue.empty()) {
    const auto current = queue.front();
    queue.pop();
    const size_t d = distance[current];
    for (const auto &neighbour : graph.get_neighbors(current)) {
      if (distance.try_emplace(neighbour, d + 1).second) {
        maxDistance = std::max(maxDistance, d + 1);
        queue.push(neighbour);
      }
    }
  }
  return maxDistance;
}

int main(int argc, char **argv) {
  const auto input = aoc::read_input(argc, argv);
  const auto lines = aoc::lines(input);

  graph_type graph;
  for (const auto &line : lines) {
    extendGraph(graph, line);
  }

  int middle;
  size_t smallestEccentricity = std::numeric_limits<size_t>::max();
  for (const auto &vertex : graph.get_vertices()) {
    const auto eccentricity = computeEccentricity(graph, vertex.first);
    if (eccentricity < smallestEccentricity) {
      smallestEccentricity = eccentricity;
      middle = vertex.second;
    }
  }

  graaf::io::to_dot(graph, std::string{AOC_DIR} + "/graph.dot");
  std::println("Middle: {}", middle);
}
