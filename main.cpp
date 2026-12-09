#include "Include/data.hpp"
#include <cstdint>
#include <iostream>
#include <print>

int main() {
  Edges adj[Pathmap::NUM_NODES][Pathmap::MAX_DEG]{};
  uint32_t deg[Pathmap::MAX_DEG];
  bidir(adj, deg, E, X, 55.26);
  bidir(adj, deg, E, L, 120.14);
  bidir(adj, deg, B, Y, 45.7);
  bidir(adj, deg, A, X, 50.0);
  bidir(adj, deg, A, T, 107.0);
  bidir(adj, deg, A, F, 50.0);
  bidir(adj, deg, A, L, 45.0);
  bidir(adj, deg, F, Y, 50.0);
  bidir(adj, deg, F, Z, 130.0);
  bidir(adj, deg, T, Z, 118.0);
  bidir(adj, deg, T, M, 100.0);
  bidir(adj, deg, M, L, 58.18);
  bidir(adj, deg, X, Y, 112.8);
  bidir(adj, deg, Z, R, 114.0);
  bidir(adj, deg, R, E, 120.0);

  std::cout << node_name(E) << " neighbors:\n";
      for (uint32_t i = 0u; i < deg[E]; ++i) {
          const Edges& e = adj[E][i];
          std::cout << "  -> " << e.to
                    << " (" << e.dist << ")\n ";
      }
  
}
