#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
  std::unordered_map<int, int> items;
  std::fstream file;
  file.open("1.txt", std::ios_base::in);
  if (!file) {
    std::cout << "Failed to open 1.txt\n";
    return 1;
  }

  int id = 0;
  while (file >> id) {
    if (items.find(id) == items.end()) {
      items[id] = 1;
    } else {
      items[id]++;
    }
  }

  std::vector<std::pair<int, int>> elems(items.begin(), items.end());
  std::sort(elems.begin(), elems.end(),
            [](std::pair<int, int> a, std::pair<int, int> b) {
              return a.second > b.second;
            });
  std::cout << elems[0].first << " " << elems[0].second << std::endl;
  std::cout << elems[1].first << " " << elems[1].second << std::endl;
  std::cout << elems[2].first << " " << elems[2].second << std::endl;
  std::cout << elems[3].first << " " << elems[3].second << std::endl;
  std::cout << (elems[0].first * elems[1].first * elems[2].first) << std::endl;
  std::cout << (elems[elems.size()-1].first * elems[elems.size()-2].first * elems[elems.size()-3].first) << std::endl;
  return 0;
}
