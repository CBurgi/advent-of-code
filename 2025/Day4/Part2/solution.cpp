#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  vector<vector<int>> warehouse;
  int row_length = 0;

  ifstream f("../input.txt");
  string line;
  while (getline(f, line)) {
    row_length = line.length();
    vector<int> row;
    for (char space : line) {
      if (space == '@') {
        row.push_back(1);
      } else {
        row.push_back(0);
      }
    }
    row.push_back(0);
    row.insert(row.begin(), 0);
    warehouse.push_back(row);
  }
  f.close();
  vector<int> empty_row(row_length + 2, 0);
  warehouse.push_back(empty_row);
  warehouse.insert(warehouse.begin(), empty_row);

  vector<vector<int>> new_warehouse = warehouse;

  int papers = 0;
  int new_papers = 0;
  do {
    new_papers = 0;
    for (int i = 1; i < warehouse.size() - 1; i++) {
      for (int j = 1; j < warehouse[i].size() - 1; j++) {
        int surround_sum = (warehouse[i - 1][j - 1] + warehouse[i - 1][j] +
                            warehouse[i - 1][j + 1] + warehouse[i][j - 1] +
                            warehouse[i][j + 1] + warehouse[i + 1][j - 1] +
                            warehouse[i + 1][j] + warehouse[i + 1][j + 1]);
        if (warehouse[i][j] == 1 && surround_sum < 4) {
          new_papers++;
          new_warehouse[i][j] = 0;
        }
      }
    }
    papers += new_papers;
    cout << "Removed " << new_papers << " papers." << endl;
    warehouse = new_warehouse;
  } while (new_papers > 0);

  cout << "Accesible papers = " << papers << endl;

  return 0;
}
