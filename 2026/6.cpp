#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

std::pair<int, std::vector<int>> get_connectivity(std::string line) {
  auto pos = line.find('-');
  int from = std::stoi(line.substr(0, pos));
  std::vector<int> to;
  while (pos != std::string::npos) {
    int old_pos = pos + 1;
    pos = line.find(',', pos + 1);

    to.push_back(std::stoi(line.substr(old_pos, pos - old_pos)));
  }
  return std::make_pair(from, to);
}

std::vector<int> bfs(std::vector<std::vector<int>> &grid, int start) {
  std::vector<int> used(1 << 17, -1);
  used[start] = 0;
  std::queue<int> q;
  q.push(start);
  while (!q.empty()) {
    auto top = q.front();
    q.pop();

    for (auto v : grid[top]) {
      if (used[v] == -1) {
        used[v] = used[top] + 1;
        q.push(v);
      }
    }
  }
  return used;
}

std::vector<std::tuple<int, int, int>>
possible_coords(std::vector<std::vector<int>> &grid, int node,
                std::vector<std::tuple<int, int, int>> &known_coords) {

  auto used = bfs(grid, node);
  std::vector<std::tuple<int, int, int>> possible_coords;
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      bool flag = true;
      for (auto [x, y, d] : known_coords) {
        if (abs(x - i) + abs(y - j) != used[d]) {
          flag = false;
          break;
        }
      }
      if (flag) {
        possible_coords.emplace_back(i, j, node);
      }
    }
  }
  return possible_coords;
}

int main() {
  std::fstream file;
  file.open("6.txt", std::ios_base::in);
  if (!file) {
    std::cerr << "Failed to open file 6.txt";
    return 1;
  }

  std::vector<std::vector<int>> grid(1 << 14);

  std::string line;
  while (file >> line) {
    auto [from, to] = get_connectivity(line);
    for (auto t : to) {
      grid[from].push_back(t);
      grid[t].push_back(from);
    }
  }

  std::vector<int> corners;
  for (int i = 0; i < grid.size(); i++) {
    if (grid[i].size() == 2) {
      corners.push_back(i);
    }
  }

  auto used0 = bfs(grid, corners[0]);
  auto used1 = bfs(grid, corners[1]);
  auto used2 = bfs(grid, corners[2]);
  auto used3 = bfs(grid, corners[3]);

  int N = std::min(used0[corners[1]], used0[corners[2]]);
  N = std::min(N, used0[corners[3]]);

  for (int i = 0; i < used1.size(); i++) {
    if (used0[i] == N && used1[i] == N && used2[i] == N && used3[i] == N) {
      std::cout << i << std::endl;
    }
  }

  std::vector<std::tuple<int, int, int>> coords{
      {47, 30, 1}, {29, 59, 2}, {56, 35, 3}};
  for (int node = 4; node < grid.size(); node++) {
    auto p_coords_2026 = possible_coords(grid, 2026, coords);
    if (p_coords_2026.size() == 1) {
      std::cout << std::get<0>(p_coords_2026[0]) << " "
                << std::get<1>(p_coords_2026[0]) << std::endl;
      return 0;
    }

    auto p_coords = possible_coords(grid, node, coords);
    if (p_coords.size() == 1)
      coords.push_back(p_coords[0]);
  }
  return 0;
}
