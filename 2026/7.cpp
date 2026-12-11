#include <cmath>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

struct Equation {
  std::vector<std::pair<int, double>> terms;
  double rhs_x, rhs_y;
};

std::vector<int> Gauss_Jordan(std::vector<std::vector<double>> &mat,
                              const int N, const double EPS = 1e-9) {
  const int rows = mat.size();
  const int cols = N + 2;
  std::vector<int> where(N, -1);

  for (int row = 0, col = 0; row < rows && col < N; col++) {
    // For each row, the column of interest would be the same index
    // For this column, find the maximum column
    // This is needed for numerical stability - this column will be the next 1
    // in row
    int sel = row;
    for (int r = row + 1; r < rows; r++) {
      if (std::fabs(mat[r][col]) > std::fabs(mat[sel][col])) {
        sel = r;
      }
    }

    // Check if the column maximum is close to zero, if true, skip the row
    if (std::fabs(mat[sel][col]) < EPS) {
      continue;
    }
    // Swap the current row and the row with the maximal column
    // Save the index of the current swaped row
    std::swap(mat[row], mat[sel]);
    where[col] = row;

    const double pivot = mat[row][col];
    for (int c = col; c < cols; c++) {
      mat[row][c] /= pivot;
    }

    for (int r = 0; r < rows; r++) {
      if (r == row)
        continue;
      const double factor = mat[r][col];
      if (std::fabs(factor) < EPS)
        continue;
      for (int c = col; c < cols; c++) {
        mat[r][c] -= factor * mat[row][c];
      }
    }
    row++;

  }

  return where;
}

int get_id(std::unordered_map<std::string, int> &map, std::string key) {
  if (map.find(key) == map.end()) {
    map[key] = map.size();
    return map[key];
  }
  return map[key];
}

int main() {
  std::fstream file;
  file.open("7.txt", std::ios_base::in);
  if (!file) {
    std::cerr << "Failed to open file 7.txt\n";
    return 1;
  }

  std::vector<Equation> equations;
  std::unordered_map<std::string, int> key_id_map;

  std::string line;
  while (std::getline(file, line)) {
    auto pos = line.find(' ');
    auto key = line.substr(0, pos);
    Equation eq;

    auto value = line.substr(pos + 1);

    // A is at +100,-1223
    auto is_at_pos = value.find("is at ");
    if (is_at_pos != std::string::npos) {
      auto comma_pos = value.find(",");
      eq.rhs_x = std::stod(value.substr(is_at_pos + 6, comma_pos));
      eq.rhs_y = std::stod(value.substr(comma_pos + 1));
      eq.terms.push_back({get_id(key_id_map, key), 1.});
    }

    // B is +17,-161 from A
    auto is_from = value.find(" from");
    if (is_from != std::string::npos) {
      auto comma_pos = value.find(",");
      eq.rhs_x = std::stod(value.substr(3, comma_pos));
      eq.rhs_y = std::stod(value.substr(comma_pos + 1, is_from));

      auto from_key = value.substr(is_from + 6);
      eq.terms.push_back({get_id(key_id_map, key), 1});
      eq.terms.push_back({get_id(key_id_map, from_key), -1});
    }

    // C is between A and B
    auto is_between = value.find("is between ");
    if (is_between != std::string::npos) {
      auto and_pos = value.find(" and ");
      std::string A_key = value.substr(11, and_pos - 11);
      std::string B_key = value.substr(and_pos + 5);

      eq.rhs_x = 0.;
      eq.rhs_y = 0;
      eq.terms.push_back({get_id(key_id_map, key), -2});
      eq.terms.push_back({get_id(key_id_map, A_key), 1});
      eq.terms.push_back({get_id(key_id_map, B_key), 1});
    }

    equations.push_back(eq);
  }

  const int N = key_id_map.size();
  std::vector<std::vector<double>> mat(equations.size(),
                                       std::vector<double>(N + 2, 0.));

  for (int i = 0; i < equations.size(); i++) {
    mat[i][N] = equations[i].rhs_x;
    mat[i][N + 1] = equations[i].rhs_y;
    for (auto [id, v] : equations[i].terms) {
      mat[i][id] += v;
    }
  }

  auto where = Gauss_Jordan(mat, N);

  auto report = [&](const std::string &key) {
    auto it = key_id_map.find(key);
    if (it == key_id_map.end()) {
      std::cerr << key << " not in the known ids.\n";
      return;
    }
    const int col = it->second;
    if (where[col] != -1) {
      for (int i = 0; i < N; i++) {
        if (i != col && std::fabs(mat[where[col]][i]) > 1e-9) {
          std::cerr << key
                    << " solution is undefined. - too many unknown terms\n";
          return;
        }
      }
    } else {
      std::cerr << key << " solution is undefined. - no equation\n";
      return;
    }
    std::cout << key << " " << std::llround(mat[where[col]][N]) << ","
              << std::llround(mat[where[col]][N + 1]) << std::endl;
  };

  report("SHOVEL");
  report("X");
  return 0;
}
