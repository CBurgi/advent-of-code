#include <iostream>
#include <fstream>
#include <string>
using namespace std;


int main() {
  int total_instructions = 0;
  const char blank = '?';

  ifstream f("../input.txt");

  string line;
  while (getline(f, line)) {
    cout << line << endl;
    int start = -1; int end = 0;
    for (int i=0; i<line.length(); i++) {
      if (line[i] != blank) {
        if (start<0) {
          start = i;
        }
        end = i;
      }
    }
    if (start == -1) {
      start = 0;
    }

    string group = line.substr(start, end - start + 1);
    cout << group << endl;
    for (int i=1; i<=group.length(); i++) {
      string pattern = group.substr(0, i);
      cout << "\t" << pattern << endl;
      bool match = true;

      for (int j=0; j<group.length(); j++) {
        if (pattern[j%i] == blank
            && group[j] != blank) {
          pattern[j%i] = group[j];
        }
        char a = group[j];
        char b = pattern[j%i];
        cout << "\t\t" << group.substr(0,j+1)
          << " = " << pattern.substr(0,j%i+1) << endl;
        if (a != blank && a != b) {
          match = false;
          break;
        }

      }

      if (match || i >= group.length()) {
        cout << "\tmatch. " << i << " instructions" << endl;
        total_instructions += i;
        break;
      }
    }
  }
  cout << "total instructions: " << total_instructions << endl;

  f.close();

  return 0;
}
