#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

unordered_map<char, int> distance_map = {
  {'r', 0},
  {'o', 1},
  {'y', 2},
  {'g', 3},
  {'b', 4},
  {'v', 5},
};
int distances[6][6] = {
  {6, 1, 2, 3, 4, 5},
  {5, 6, 1, 2, 3, 4},
  {4, 5, 6, 1, 2, 3},
  {3, 4, 5, 6, 1, 2},
  {2, 3, 4, 5, 6, 1},
  {1, 2, 3, 4, 5, 6}
};

int getDist(char last, char next) {
  int last_pos = distance_map[last];
  int next_pos = distance_map[next];

  return distances[last_pos][next_pos];
}
int main() {
  ifstream f("../input.txt");

  string line;
  getline(f, line);

  char last_c = 'r';
  int total_distance = 0;
  for (char c: line) {
    total_distance += getDist(last_c, c);
    cout << last_c << " -> " << c << " distance: " << total_distance << endl;
    last_c = c;
  }

  f.close();
}
