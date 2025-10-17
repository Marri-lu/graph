# Graph Social Network Implementation in C

Implementation of a directed social network graph with visualization and analysis capabilities.

## Features

- **Graph Management**: Add/remove vertices and edges
- **Relationship Rating**: Edges have ratings from -10 to 10
- **Analysis Algorithms**:
  - Shortest path finding (BFS)
  - Friend search up to specified depth
  - Strongly Connected Components (SCC) detection
- **Visualization**: PNG export via Graphviz
- **Interface**: Interactive menu with Russian language support

## Build & Run
```bash
# Install dependencies
sudo apt install build-essential graphviz libgraphviz-dev libreadline-dev

# Build
make

# Run
./lab5
