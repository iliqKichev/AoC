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
      {47, 30, 1},   {29, 59, 2},   {56, 35, 3},   {48, 44, 8},   {21, 38, 9},
      {56, 40, 13},  {59, 53, 15},  {55, 57, 17},  {34, 27, 18},  {28, 40, 19},
      {52, 34, 20},  {50, 29, 22},  {52, 46, 25},  {23, 31, 32},  {47, 34, 33},
      {56, 45, 36},  {54, 31, 39},  {55, 53, 40},  {52, 51, 45},  {60, 51, 47},
      {37, 30, 48},  {56, 46, 50},  {57, 49, 52},  {52, 35, 54},  {20, 33, 56},
      {46, 34, 57},  {56, 57, 58},  {48, 52, 59},  {40, 34, 62},  {23, 34, 66},
      {60, 53, 67},  {48, 64, 71},  {49, 65, 79},  {49, 31, 81},  {53, 43, 82},
      {42, 31, 83},  {55, 49, 89},  {25, 39, 93},  {58, 50, 94},  {46, 30, 95},
      {28, 39, 97},  {49, 53, 98},  {55, 47, 100}, {51, 52, 102}, {51, 35, 103},
      {50, 34, 104}, {52, 41, 106}, {29, 34, 108}, {50, 49, 109}, {51, 31, 114},
      {26, 31, 115}, {50, 41, 116}, {44, 26, 117}, {23, 32, 118}, {25, 33, 119},
      {54, 40, 122}, {35, 30, 124}, {50, 30, 128}, {40, 26, 131}, {53, 36, 134},
      {56, 50, 135}, {55, 58, 139}, {60, 34, 142}, {53, 66, 143}, {22, 40, 144},
      {48, 58, 145}, {53, 52, 146}, {42, 30, 148}, {47, 27, 149}, {49, 30, 151},
      {48, 29, 153}, {36, 26, 155}};

  int node = 2026;
  auto used = bfs(grid, node);
  std::vector<std::pair<int, int>> possible_coords;
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < 100; j++) {
      bool flag = true;
      for (auto [x, y, d] : coords) {
        if (abs(x - i) + abs(y - j) != used[d]) {
          flag = false;
          break;
        }
      }
      if (flag) {
        possible_coords.emplace_back(i, j);
      }
    }
  }
  if (possible_coords.size() == 1)
    std::cout << possible_coords[0].first << " " << possible_coords[0].second
              << " " << node << std::endl;

  return 0;
}
