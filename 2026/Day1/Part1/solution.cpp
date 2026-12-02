#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

int getMax(unordered_map<int, int> map){
  auto max = max_element(
    map.begin(), map.end(),
    [](const auto& a, const auto& b) {
      return a.second > b.second;
    }
  );

  return max->first;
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

  int maxes[] = {0, 0, 0};
  int maxes_product = 1;
  for (int i=0; i<3; i++) {
    maxes[i] = getMax(ids);
    ids.erase(maxes[i]);
    maxes_product *= maxes[i];
  }

  cout << "Maxes = ";
  for (int i=0; i<3; i++) {
    cout << maxes[i];
    if (i < 2) {
      cout << ", ";
    }
  }
  cout << " - product = " << maxes_product << endl;

  return 0;
}
