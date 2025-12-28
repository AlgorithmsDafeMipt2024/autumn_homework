#include <gtest/gtest.h>

#include <algorithm>
#include <utility>
#include <vector>

#include "src/graph.hpp"

namespace {

std::pair<int, int> NormalizeEdge(std::pair<int, int> e) {
  if (e.first > e.second) std::swap(e.first, e.second);
  return e;
}

std::vector<std::pair<int, int>> NormalizeSortEdges(
    std::vector<std::pair<int, int>> edges) {
  for (auto& e : edges) e = NormalizeEdge(e);
  std::sort(edges.begin(), edges.end());
  return edges;
}

}  // namespace

TEST(BridgesTest, SimpleChain) {
  Graph g(4);
  g.AddEdge(0, 1);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);

  auto bridges = NormalizeSortEdges(g.FindBridges());
  auto expected = NormalizeSortEdges({{0, 1}, {1, 2}, {2, 3}});

  ASSERT_EQ(bridges, expected);

  auto aps = g.FindArticulationPoints();
  std::vector<int> expected_ap = {1, 2};
  ASSERT_EQ(aps, expected_ap);
}

TEST(BridgesTest, CycleGraph) {
  Graph g(4);
  g.AddEdge(0, 1);
  g.AddEdge(1, 2);
  g.AddEdge(2, 3);
  g.AddEdge(3, 0);

  ASSERT_TRUE(g.FindBridges().empty());
  ASSERT_TRUE(g.FindArticulationPoints().empty());
}

TEST(BridgesTest, CycleWithTail) {
  Graph g(5);
  g.AddEdge(0, 1);
  g.AddEdge(1, 2);
  g.AddEdge(2, 0);
  g.AddEdge(2, 3);
  g.AddEdge(3, 4);

  auto bridges = NormalizeSortEdges(g.FindBridges());
  auto expected = NormalizeSortEdges({{2, 3}, {3, 4}});

  ASSERT_EQ(bridges, expected);

  auto aps = g.FindArticulationPoints();
  std::vector<int> expected_ap = {2, 3};
  ASSERT_EQ(aps, expected_ap);
}

TEST(BridgesTest, TreeGraph) {
  Graph g(6);
  g.AddEdge(0, 1);
  g.AddEdge(1, 2);
  g.AddEdge(1, 3);
  g.AddEdge(3, 4);
  g.AddEdge(3, 5);

  ASSERT_EQ(static_cast<int>(g.FindBridges().size()), 5);

  auto aps = g.FindArticulationPoints();
  std::vector<int> expected_ap = {1, 3};
  ASSERT_EQ(aps, expected_ap);
}

TEST(BridgesTest, ParallelEdgesNoBridge) {
  Graph g(2);
  g.AddEdge(0, 1);
  g.AddEdge(0, 1);

  ASSERT_TRUE(g.FindBridges().empty());
  ASSERT_TRUE(g.FindArticulationPoints().empty());
}

TEST(BridgesTest, AdjListConstructor) {
  std::vector<std::vector<int>> adj(4);
  adj[0].push_back(1);
  adj[1].push_back(0);
  adj[1].push_back(2);
  adj[2].push_back(1);
  adj[2].push_back(3);
  adj[3].push_back(2);

  Graph g(adj);

  auto bridges = NormalizeSortEdges(g.FindBridges());
  auto expected = NormalizeSortEdges({{0, 1}, {1, 2}, {2, 3}});

  ASSERT_EQ(bridges, expected);
}
