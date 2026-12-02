#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

unordered_map<char, int> distance_map = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
int distances[6][6] = {{6, 1, 2, 3, 4, 5}, {5, 6, 1, 2, 3, 4},
                       {4, 5, 6, 1, 2, 3}, {3, 4, 5, 6, 1, 2},
                       {2, 3, 4, 5, 6, 1}, {1, 2, 3, 4, 5, 6}};

int getDist(char last, char next) {
  int last_pos = distance_map[last];
  int next_pos = distance_map[next];

  return distances[last_pos][next_pos];
}
int main() {

  unordered_map<char, int> frequency_map = {
      {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0},
  };

  ifstream f("../input.txt");
  string line;
  getline(f, line);

  for (char c : line) {
    frequency_map[c]++;
  }

  // reversed for max dist, still starts at r
  string colours = "rvbgyo";

  char last_c = 'r';
  int total_distance = 0;
  for (char c : colours) {
    if (frequency_map[c] > 0) {
      total_distance += getDist(last_c, c);
      total_distance += 6 * (frequency_map[c] - 1);
      cout << last_c << " -> " << c
        << " " << frequency_map[c] << " times."
        << " distance: " << total_distance << endl;
      last_c = c;
    }
  }

  total_distance += frequency_map['r'] * 6;

  f.close();
}
