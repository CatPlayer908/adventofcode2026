#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>

using namespace std;

long long lengthAfterStep(long long n, long long initialLength) {
  return initialLength + n * (n + 1) / 2;
}

long long findStep(long long pos, long long initialLength) {
  long long low = 1;
  long long high = 1;

  while (lengthAfterStep(high, initialLength) < pos) {
    high *= 2;
  }

  while (low < high) {

    long long middle = low + (high - low) / 2;

    if (lengthAfterStep(middle, initialLength) >= pos) {
      high = middle;
    } else {
      low = middle + 1;
    }
  }

  return low;
}

int main() {

  string seed;
  string password = "";
  long long passwordStart = 0;
  long long passwordLength = 0;
  long long pos = 0;
  long long step = 1;
  long long prevLength = 0;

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

  long long initialLength = seed.length();

  for (long long i = 0; i < passwordLength; i++) {

    pos = passwordStart + i;

    while (pos > initialLength) {

      long long step = findStep(pos, initialLength);
      long long prevLength = lengthAfterStep(step - 1, initialLength);

      pos = 2 * step - (pos - prevLength);
    }
    password += seed[pos - 1];
  }

  auto end = chrono::steady_clock::now();

  auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

  cout << "The password is: " << password << endl;
  cout << "Time: " << duration.count() << " microseconds" << endl;

  return 0;
}