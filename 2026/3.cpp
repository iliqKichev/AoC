#include <fstream>
#include <iostream>
#include <vector>

std::vector<bool> convert_sym_to_bool(std::string s) {
  std::vector<bool> ans(s.size(), false);
  for (int i = 0; i < s.size(); i++) {
    ans[i] = s[i] == '#';
  }
  return ans;
}

int main() {
  std::fstream file;
  file.open("3.txt", std::ios_base::in);
  if (!file) {
    std::cout << "Failed to open file 3.txt\n";
    return 1;
  }

  std::vector<std::vector<bool>> trees;
  std::string s;
  while (file >> s) {
    trees.push_back(convert_sym_to_bool(s));
  }

  int n = std::min(trees.size(), trees[0].size());
  int squares = 0;
  for (int k = 0; k < trees.size(); k++) {
    for (int l = 1; l < trees[0].size(); l++) {
      // std::cout << "-------------\n";
      // std::cout << "k=" << k << " l=" << l << "\n";
      for (int i = 0; i + k + l < trees.size(); i++) {
        for (int j = k; j + l < trees[0].size(); j++) {
          // std::cout << i << " " << j << "\t";
          // std::cout << i + k << " " << j + l << "\t";
          // std::cout << i + k + l << " " << j - k + l << "\t";
          // std::cout << i + l << " " << j - k << std::endl;

          // std::cout << "------\n";
          if (trees[i][j] && trees[i + k][j + l] &&
              trees[i + k + l][j - k + l] && trees[i + l][j - k]) {
            squares++;
          }
        }
      }
    }
  }
  std::cout << squares << std::endl;

  return 0;
}
