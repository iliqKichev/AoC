#include <fstream>
#include <iostream>

int get_commands(std::string line) {
  // std::cout << "Line: " << line << std::endl;
  for (int p_size = 1; p_size < line.size(); p_size++) {
    std::string s(p_size, '?');
    bool could_work = true;
    // std::cout << "--------\n";
    // std::cout << "P SIZE: " << p_size  << " " << s << std::endl;
    for (int j = 0; j < p_size && could_work; j++) {
      for (int i = j; i < line.size(); i += p_size) {
        // std::cout << i << " " << j << ": " << line[i] << " " << s[j] << std::endl;
        if (s[j] == '?' && line[i] != '?') {
          s[j] = line[i];
        } else if (s[j] != '?' && line[i] != '?' && line[i] != s[j]) {
          could_work = false;
          break;
        }
      }
    }
    if (could_work) {
      return p_size;
    }
  }
  return line.size();
}

int main() {
  std::fstream file;
  file.open("4.txt", std::ios_base::in);
  if (!file) {
    std::cerr << "Failed to open file 4.txt\n";
    return 1;
  }
  std::string line, long_line = "";
  int comms = 0;
  while(file >> line){
   comms += get_commands(line); 
    long_line += line;
  }
  std::cout << comms << std::endl;
  std::cout << get_commands(long_line) << std::endl;

  return 0;
}
