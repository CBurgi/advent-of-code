#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

int append(int num, string s_a) {
  int a = stoi(s_a);

  return (num * 10) + a;
}
int multiply(int num, string s_a) {
  int a = stoi(s_a);

  return num * a;
}
int divide(int num, string s_a) {
  if (num == 0) {
    return num;
  }
  int a = stoi(s_a);

  return num / a;
}
int replace(int num, string s_a, string s_b) {
  string s_num = to_string(num);

  string s_new_num = regex_replace(s_num, regex(s_a), s_b);
  return stoi(s_new_num);
}
int octal(int num) {
  vector<int> a_octal;
  while (num > 0) {
    int r = num % 8;
    num /= 8;
    a_octal.push_back(r);
  }
  int octal = 0;
  while (a_octal.size() > 0) {
    octal *= 10;
    octal += a_octal.back();
    a_octal.pop_back();
  }

  return octal;
}
int backspace(int num) {
  if (num == 0)
    return num;
  return num / 10;
}

int func(int num, string button) {
  regex m(R"(\[\*\d\])");
  if (regex_match(button, m)) {
    cout << "multiply" << endl;
    return multiply(num, button.substr(2, 1));
  }
  regex d(R"(\[\/\d\])");
  if (regex_match(button, d)) {
    cout << "divide" << endl;
    return divide(num, button.substr(2, 1));
  }
  regex r(R"(\[\d(->)\d\])");
  if (regex_match(button, r)) {
    cout << "replace" << endl;
    return replace(num, button.substr(1, 1), button.substr(4, 1));
  }
  regex o(R"(\[(oct)\])");
  if (regex_match(button, o)) {
    cout << "octal" << endl;
    return octal(num);
  }
  regex b(R"(\[(bksp)\])");
  if (regex_match(button, b)) {
    cout << "backspace" << endl;
    return backspace(num);
  }
  cout << "append" << endl;
  return append(num, button.substr(1, 1));
}

bool num(string button) {
  regex n(R"(\[\d\])");
  return regex_match(button, n);
}

int main() {
  vector<string> commands;

  ifstream f("../input.txt");

  string line;
  getline(f, line);
  stringstream ss(line);
  string comm;
  while (getline(ss, comm, ' ')) {
    commands.push_back(comm);
  }

  int total = 0;
  unordered_set<int> nums = {0};
  for (string c1 : commands) {
    if (!num(c1))
      continue;
    int combo1 = func(0, c1);
    if (nums.find(combo1) == nums.end()) {
      cout << c1 << ": " << combo1 << endl;
      total += combo1;
      nums.insert(combo1);
    }
    cout << endl;
    for (string c2 : commands) {
      int combo2 = func(func(0, c1), c2);
      if (nums.find(combo2) == nums.end()) {
        cout << c1 << c2 << ": " << combo2 << endl;
        total += combo2;
        nums.insert(combo2);
      }
      cout << endl;
      for (string c3 : commands) {
        int combo3 = func(func(func(0, c1), c2), c3);
        if (nums.find(combo3) == nums.end()) {
          cout << c1 << c2 << c3 << ": " << combo3 << endl;
          total += combo3;
          nums.insert(combo3);
        }
        cout << endl;
      }
    }
  }
  cout << "total = " << total << endl;

  f.close();
  return 0;
}
