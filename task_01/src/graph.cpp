#include "src/graph.hpp"

#include <algorithm>

Graph::Graph(int vertices) : n_(vertices), g_(vertices) {}

Graph::Graph(const std::vector<std::vector<int>>& adj_list_undirected)
    : n_(static_cast<int>(adj_list_undirected.size())), g_(n_) {
  for (int u = 0; u < n_; ++u) {
    for (int v : adj_list_undirected[u]) {
      if (v < 0 || v >= n_) continue;
      if (u <= v) AddEdge(u, v);
    }
  }
}

void Graph::AddEdge(int u, int v) {
  if (u < 0 || u >= n_ || v < 0 || v >= n_) return;
  int id = edge_id_++;
  g_[u].push_back(Edge{v, id});
  g_[v].push_back(Edge{u, id});
  computed_ = false;
}

std::vector<std::pair<int, int>> Graph::FindBridges() {
  ComputeCritical();
  return bridges_;
}

std::vector<int> Graph::FindArticulationPoints() {
  ComputeCritical();
  std::vector<int> res;
  for (int v = 0; v < n_; ++v) {
    if (is_articulation_[v]) res.push_back(v);
  }
  std::sort(res.begin(), res.end());
  return res;
}

void Graph::ComputeCritical() {
  if (computed_) return;
  computed_ = true;

  timer_ = 0;
  visited_.assign(n_, 0);
  tin_.assign(n_, -1);
  low_.assign(n_, -1);
  is_articulation_.assign(n_, 0);
  bridges_.clear();

  for (int v = 0; v < n_; ++v) {
    if (!visited_[v]) Dfs(v, -1);
  }

  for (auto& e : bridges_) {
    if (e.first > e.second) std::swap(e.first, e.second);
  }
  std::sort(bridges_.begin(), bridges_.end());
  bridges_.erase(std::unique(bridges_.begin(), bridges_.end()),
                 bridges_.end());
}

void Graph::Dfs(int v, int parent_edge_id) {
  visited_[v] = 1;
  tin_[v] = timer_;
  low_[v] = timer_;
  ++timer_;

  int children = 0;

  for (const Edge& e : g_[v]) {
    int to = e.to;
    if (e.id == parent_edge_id) continue;

    if (visited_[to]) {
      low_[v] = std::min(low_[v], tin_[to]);
      continue;
    }

    Dfs(to, e.id);
    low_[v] = std::min(low_[v], low_[to]);

    if (low_[to] > tin_[v]) {
      bridges_.push_back(std::make_pair(v, to));
    }

    if (parent_edge_id != -1 && low_[to] >= tin_[v]) {
      is_articulation_[v] = 1;
    }

    ++children;
  }

  if (parent_edge_id == -1 && children > 1) {
    is_articulation_[v] = 1;
  }
}
