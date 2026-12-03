// put ranges into array of vectors
// for each range, check each existing vector
//  if start < v_start && end > v_start
//    v_start = start
//  if end > v_end && start < v_end
//    v_end = end
//
//  for each id, check each vector
//    if between, fresh

#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

int main() {
  vector<array<double, 2>> ranges;
  int fresh_ids = 0;

  bool ids = false;
  ifstream f("../input.txt");
  string line;
  while (getline(f, line)) {
    if (line.empty()) {
      ids = true;
      continue;
    }

    if (!ids) {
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
    } else {
      double id = stod(line);
      for (int i=0; i<ranges.size(); i++) {
        cout << id << " - " << ranges[i][0] << "-" << ranges[i][1] << endl;
        if ( ranges[i][0] <= id && ranges[i][1] >= id ) {
          fresh_ids++;
          break;
        }
      }
    }
  }

  cout << fresh_ids << " fresh ingredients." << endl;

  f.close();
}
