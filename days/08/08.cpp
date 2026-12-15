#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>

using namespace std;

int main() {

  string seed;
  int passwordStart = 0;
  int passwordLength = 0;

  auto start = chrono::steady_clock::now();

  ifstream input("days/08/input.txt");
  if (!input.is_open()) {
    cerr << "Could not open input.txt" << endl;
    return 1;
  }

  if (!(input >> seed >> passwordStart >> passwordLength)) {
    cerr << "Failed to read puzzle input!" << endl;
    return 1;
  }

  int step = 1;

  while (seed.length() < passwordStart + passwordLength - 1) {

    string extracted = seed.substr(step - 1, step);

    reverse(extracted.begin(), extracted.end());

    seed += extracted;

    step++;
  }

  string password = seed.substr(passwordStart - 1, passwordLength);

  auto end = chrono::steady_clock::now();

  auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

  cout << "The password is: " << password << endl;
  cout << "Time: " << duration.count() << " microseconds" << endl;

  return 0;
}