#include <iostream>
#include <memory>
#include <regex>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

class Button {
public:
  virtual std::string action(std::string display) { return display; }
};

class AppendButton : public Button {
private:
  std::string val;

public:
  AppendButton(std::string s) { this->val = s.substr(1, s.size() - 2); }
  std::string action(std::string display) override {
    if (display == "0")
      return val;
    if (display.size() == 4) {
      return display;
    }
    return display + val;
  }
};

class DivideButton : public Button {
private:
  int val;

public:
  DivideButton(std::string s) {
    this->val = std::stoi(s.substr(2, s.size() - 3));
  }
  std::string action(std::string display) override {
    return std::to_string(std::stoi(display) / val);
  }
};

class MultButton : public Button {
private:
  int val;

public:
  MultButton(std::string s) {
    this->val = std::stoi(s.substr(2, s.size() - 3));
  }
  std::string action(std::string display) override {
    auto res = std::to_string(std::stoi(display) * val);
    if (res.size() > 4)
      return display;
    else {
      return res;
    }
  }
};

class Backspace : public Button {
public:
  std::string action(std::string display) override {
    if (display.size() == 1)
      return "0";
    return display.substr(0, display.size() - 1);
  };
};

class OctalButton : public Button {
public:
  std::string action(std::string display) override {
    std::stringstream ss;
    ss << std::oct << std::stoi(display);
    if (ss.str().size() > 4) {
      return display;
    }
    return ss.str();
  }
};

class ReplaceButton : public Button {
private:
  std::string from, to;

public:
  ReplaceButton(std::string s) {
    auto pos = s.find("->", 1);
    auto end = s.find("]");
    this->from = s.substr(1, pos - 1);
    this->to = s.substr(pos + 2, end - pos - 2);
  }
  std::string action(std::string display) override {
    return std::regex_replace(display, std::regex(from), to);
  }
};

int main() {

  std::vector<std::unique_ptr<Button>> buts;
  buts.push_back(std::make_unique<AppendButton>(AppendButton("[9]")));
  buts.push_back(std::make_unique<AppendButton>(AppendButton("[7]")));
  buts.push_back(std::make_unique<MultButton>(MultButton("[*9]")));
  buts.push_back(std::make_unique<MultButton>(MultButton("[*7]")));
  buts.push_back(std::make_unique<DivideButton>(DivideButton("[/3]")));
  buts.push_back(std::make_unique<Backspace>(Backspace()));
  buts.push_back(std::make_unique<OctalButton>(OctalButton()));
  buts.push_back(std::make_unique<ReplaceButton>(ReplaceButton("[1->9]")));
  buts.push_back(std::make_unique<ReplaceButton>(ReplaceButton("[0->3]")));

  std::unordered_set<std::string> possible = {"0"};
  int old_size = -1;
  while (old_size != possible.size()) {
    old_size = possible.size();
    for (auto &p : possible) {
      for (int i = 0; i < buts.size(); i++) {
        possible.insert(buts[i]->action(p));
      }
    }
  }

  int sum = 0;
  for (auto &p : possible) {
    sum += std::stoi(p);
    // std::cout << p << std::endl;
  }
  std::cout << sum << std::endl;
  return 0;
}
