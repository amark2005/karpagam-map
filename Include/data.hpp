#pragma once
#include <cmath>
#include <cstdint>
#include <print>

enum Node : uint32_t {
  E = 0u, // entrance
  B = 1u, // B block
  A = 2u, // A block
  F = 3u, // Food court
  T = 4u, // Thermal lab
  M = 5u, // Mech
  L = 6u, // Library
  R = 7u, // ragavendra xerox
  X = 8u, // router dummy
  Y = 9u, // router dummy
  Z = 10u, // router dummy
  EE=11u //E Block
};

class Edges {
public:
  uint32_t to;
  double dist;
};

class Pathmap {
public:
  static constexpr uint32_t NUM_NODES = 12u;
  static constexpr uint32_t MAX_DEG = 12;

private:
};

inline const char *node_name(uint32_t id) {
  switch (id) {
  case E:
    return "Entrance";
  case B:
    return "B-Block";
  case A:
    return "A-Block";
  case F:
    return "Food Court";
  case T:
    return "Thermal Lab";
  case M:
    return "Mechanical Block";
  case L:
    return "Library";
  case R:
    return "Ragavendra Xerox";
  case X:
    return "Router X";
  case Y:
    return "Router Y";
  case Z:
    return "Router Z";
  case EE:
    return "E-Block";  
  default:
    return "Unknown";
  }
}

inline void bidir(Edges a[Pathmap::NUM_NODES][Pathmap::MAX_DEG],
                  uint32_t deg[Pathmap::NUM_NODES], uint32_t u, uint32_t v,
                  double dist) {
  if (deg[u] < Pathmap::MAX_DEG && (v < Pathmap::NUM_NODES)) {
    a[u][deg[u]] = Edges{v, dist};
    deg[u] += 1u;
  }
  if (deg[v] < Pathmap::MAX_DEG) {
    a[v][deg[v]] = Edges{u, dist};
    deg[v] += 1u;
  }
}

// AI Generated Block
inline void print_map(const Edges adj[Pathmap::NUM_NODES][Pathmap::MAX_DEG],
                      const uint32_t deg[Pathmap::NUM_NODES]) {
  std::println("\n=== CAMPUS GRAPH MAP ===");
  for (uint32_t u = 0u; u < Pathmap::NUM_NODES; ++u) {
    std::println("[{}] {}", u, node_name(u));
    for (uint32_t i = 0u; i < deg[u]; ++i) {
      uint32_t v = adj[u][i].to;
      double w = adj[u][i].dist;
      const char *branch = ((i + 1u) == deg[u]) ? "    `-- " : "    |-- ";
      std::println("{}--[{}m]--> [{}] {}", branch, w, v, node_name(v));
    }
  }
  std::println("========================\n");
}

// Ai generated Block for python integration
inline void dump_json(const Edges adj[Pathmap::NUM_NODES][Pathmap::MAX_DEG],
                      const uint32_t deg[Pathmap::NUM_NODES]) {
  std::printf("{\"nodes\":[");
  for (uint32_t u = 0u; u < Pathmap::NUM_NODES; ++u) {
    if (u) std::putchar(',');
    std::printf("{\"id\":%u,\"name\":\"%s\"}", u, node_name(u));
  }
  std::printf("],\"edges\":[");
  bool first = true;
  for (uint32_t u = 0u; u < Pathmap::NUM_NODES; ++u) {
    for (uint32_t i = 0u; i < deg[u]; ++i) {
      uint32_t v = adj[u][i].to;
      if (u < v) {
        if (!first) std::putchar(',');
        first = false;
        std::printf("{\"u\":%u,\"v\":%u,\"w\":%.2f}",
                    u, v, adj[u][i].dist);
      }
    }
  }
  std::printf("]}\n");
}
