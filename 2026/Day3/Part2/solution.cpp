#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  vector<vector<bool>> forest;

  ifstream f("../input.txt");
  string line;
  while (getline(f, line)) {
    cout << line << endl;
    vector<bool> row;
    for (char c : line) {
      if (c == '#') {
        row.push_back(true);
      } else {
        row.push_back(false);
      }
    }
    forest.push_back(row);
  }
  f.close();

  int squares = 0;

  int w = forest[0].size();
  int h = forest.size();
  for (int i = 0; i < h; i++) {
    for (int j = 0; j < w; j++) {
      if (!forest[i][j]) {
        continue;
      }

      for (int n = 0; n <= j && i + n < h; n++) {
        for (int m = 1; i + m + n < h && j + m < w; m++) {
          if (forest[i + n][j + m] && forest[i + m][j - n] &&
              forest[i + n + m][j + m - n]) {
            squares++;
            cout << "square at " << i << "," << j << " to " << i + n << ","
                 << j + m << endl;
          }
        }
      }

      // for (int n=1; n<min(h-i, w-j); n++) {
      //   if (                   forest[i][j+n]
      //       && forest[i+n][j] && forest[i+n][j+n]) {
      //     squares++;
      //     cout << "square at " << i << "," << j
      //       << " to " << i+n << "," << j+n << endl;
      //   }
      // }
    }
  }

  cout << squares << " squares." << endl;
}
