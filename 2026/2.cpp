#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int get_id(char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  return -1;
}

int get_dist(char from, char to) {
  auto from_id = get_id(from);
  auto to_id = get_id(to);

  auto next_dist = to_id - from_id;

  if (next_dist <= 0) {
    return next_dist + 6;
  } else {
    return next_dist;
  }
}

int main() {
  std::fstream file;
  file.open("2.txt", std::ios_base::in);
  if (!file) {
    std::cout << "Failed to read 2.txt\n";
    return 1;
  }

  // std::string s = "roygbv";
  // for(auto f: s){
  //   std::cout << f;
  //   for(auto t: s){
  //     std::cout << "\t" << get_dist(f, t);
  //   }
  //   std::cout << "\n";
  // }

  std::vector<int> numbers = {0, 0, 0, 0, 0, 0};
  int dist = 0;
  char from = 'r', to;
  while (file >> to) {
    numbers[get_id(to)]++;
    dist += get_dist(from, to);
    from = to;
  }
  std::cout << dist << std::endl;

  int real_dist = numbers[0] * 6;
  for (int i = 5; i > 0; i--) {
    real_dist += numbers[i] * 6 - 1;
  }
  std::cout << real_dist << std::endl;

  return 0;
}
