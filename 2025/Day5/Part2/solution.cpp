// put ranges into array of vectors
// for each range, check each existing vector
//  if start < v_start && end > v_start
//    v_start = start
//  if end > v_end && start < v_end
//    v_end = end
//
//  for each id, check each vector
//    if between, fresh

#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

int main() {
  vector<array<double, 2>> ranges;
  int fresh_ids = 0;

  ifstream f("../input.txt");
  string line;
  while (getline(f, line)) {
    if (line.empty()) {
      break;
    }

    stringstream ss(line);
    string num;
    array<double, 2> range;
    for (int i = 0; i < 2; i++) {
      getline(ss, num, '-');
      range[i] = stod(num);
    }
    // bool inserted = false;
    // for (int i=0; i<ranges.size(); i++) {
    //   if (range[0] < ranges[i][0]
    //       && range[1] > ranges[i][0]) {
    //     ranges[i][0] = range[0];
    //     inserted = true;
    //   }
    //   if (range[0] < ranges[i][1]
    //       && range[1] > ranges[i][1]) {
    //     ranges[i][1] = range[1];
    //     inserted = true;
    //   }
    //   if (inserted) {
    //     break;
    //   }
    // }
    // if (!inserted) {
    ranges.push_back(range);
    // }
  }

  sort(ranges.begin(), ranges.end(),
       [](const std::array<int, 2> &a, const std::array<int, 2> &b) {
         return a[0] < b[0];
       });

  for (auto it = ranges.begin() + 1; it != ranges.end(); ) {
    if ()
  }

  cout << fresh_ids << " fresh ingredients." << endl;

  f.close();
}
