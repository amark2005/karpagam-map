#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.11"
# dependencies = ["networkx", "matplotlib"]
# ///

import json
import subprocess
import sys
import networkx as nx
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch

# ---- 1. Get graph data from the C++ binary -------------------------------
def load_graph() -> dict:
    try:
        out = subprocess.check_output(["./a.out"], text=True)
    except FileNotFoundError:
        sys.exit("Build first:  ./a.out not found (run ./run.zsh)")
    # dump_json is the last line of stdout
    for line in reversed(out.splitlines()):
        line = line.strip()
        if line.startswith("{"):
            return json.loads(line)
    sys.exit("Could not find JSON in program output")

# ---- 2. Hand-tuned positions (x, y) so it looks like a campus -------------
POS = {
    "Entrance":          (0.0, 0.0),
    "B-Block":           (0.0, 1.5),
    "Router Y":          (1.5, 1.5),
    "Router X":          (1.5, 0.0),
    "A-Block":           (3.0, 0.0),
    "Food Court":        (3.0, 1.5),
    "Router Z":          (4.5, 1.5),
    "Thermal Lab":       (4.5, 0.0),
    "Mechanical Block":  (6.0, 0.0),
    "Library":           (6.0, 1.5),
    "Ragavendra Xerox":  (7.5, 1.5),
}

# Aesthetic: entrances / buildings vs routers
BUILDING_COLOR = "#2E86AB"
ROUTER_COLOR   = "#F18F01"
ENTRANCE_COLOR = "#C73E1D"

# ---- 3. Render -----------------------------------------------------------
def render(data: dict) -> None:
    G = nx.Graph()
    names = {n["id"]: n["name"] for n in data["nodes"]}
    for n in data["nodes"]:
        G.add_node(names[n["id"]])
    for e in data["edges"]:
        G.add_edge(names[e["u"]], names[e["v"]], weight=e["w"])

    pos = {name: POS[name] for name in G.nodes}

    fig, ax = plt.subplots(figsize=(14, 5))
    ax.set_facecolor("#FAFAFA")
    fig.patch.set_facecolor("#FAFAFA")

    # edges with distance labels
    nx.draw_networkx_edges(G, pos, ax=ax, width=2.2, edge_color="#BBBBBB")
    labels = {(names[e["u"]], names[e["v"]]): f"{e['w']:g} m"
              for e in data["edges"]}
    nx.draw_networkx_edge_labels(G, pos, edge_labels=labels, ax=ax,
                                 font_size=9, font_color="#555555",
                                 bbox=dict(boxstyle="round,pad=0.2",
                                           fc="white", ec="none", alpha=0.85))

    # node colors
    colors = []
    for n in G.nodes:
        if n == "Entrance":
            colors.append(ENTRANCE_COLOR)
        elif n.startswith("Router"):
            colors.append(ROUTER_COLOR)
        else:
            colors.append(BUILDING_COLOR)

    nx.draw_networkx_nodes(G, pos, ax=ax, node_size=2400,
                           node_color=colors, edgecolors="white",
                           linewidths=2.5)

    # node labels with subtle white box
    for name, (x, y) in pos.items():
        ax.text(x, y, name.replace(" ", "\n"), ha="center", va="center",
                fontsize=8, color="white", fontweight="bold")

    ax.set_title("College Campus Map", fontsize=16, fontweight="bold",
                 pad=20, color="#333333")
    ax.axis("off")
    ax.margins(0.12)
    plt.tight_layout()
    plt.savefig("campus_map.png", dpi=150, bbox_inches="tight")
    print("Saved → campus_map.png")
    plt.show()

if __name__ == "__main__":
    render(load_graph())