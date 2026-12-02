#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

int getMin(unordered_map<int, int> map){
  auto min = min_element(
    map.begin(), map.end(),
    [](const auto& a, const auto& b) {
      return a.second < b.second;
    }
  );

  return min->first;
}

int main() {
  unordered_map<int, int> ids;

  ifstream f("../input.txt");

  string line;
  while (getline(f, line)) {
    int num = stoi(line);
    if(ids.find(num) != ids.end()) {
      ids[num]++;
    } else {
      ids[num] = 1;
    }
    cout << line
      << " - total: "
      << ids[num]
      << endl; 
  }

  f.close();

  int mins[] = {0, 0, 0};
  int mins_product = 1;
  for (int i=0; i<3; i++) {
    mins[i] = getMin(ids);
    ids.erase(mins[i]);
    mins_product *= mins[i];
  }

  cout << "mins = ";
  for (int i=0; i<3; i++) {
    cout << mins[i];
    if (i < 2) {
      cout << ", ";
    }
  }
  cout << " - product = " << mins_product << endl;

  return 0;
}
