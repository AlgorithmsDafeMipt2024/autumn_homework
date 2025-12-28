#ifndef SRC_GRAPH_HPP_
#define SRC_GRAPH_HPP_

#include <utility>
#include <vector>

class Graph {
 public:
  explicit Graph(int vertices);
  explicit Graph(const std::vector<std::vector<int>>& adj_list_undirected);

  void AddEdge(int u, int v);

  std::vector<std::pair<int, int>> FindBridges();
  std::vector<int> FindArticulationPoints();

 private:
  struct Edge {
    int to;
    int id;
  };

  void ComputeCritical();
  void Dfs(int v, int parent_edge_id);

  int n_ = 0;
  int edge_id_ = 0;
  int timer_ = 0;

  std::vector<std::vector<Edge>> g_;

  std::vector<int> visited_;
  std::vector<int> tin_;
  std::vector<int> low_;

  std::vector<int> is_articulation_;
  std::vector<std::pair<int, int>> bridges_;

  bool computed_ = false;
};

#endif  
