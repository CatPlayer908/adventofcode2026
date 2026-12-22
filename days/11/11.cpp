#include <algorithm>
#include <chrono>
#include <climits>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Range {
  long long lo, hi;
};

int main() {

  auto start = chrono::steady_clock::now();

  ifstream input("days/11/input.txt");

  if (!input.is_open()) {
    cerr << "Could not open input.txt" << endl;
    return 1;
  }

  vector<string> lines;
  string line;

  while (getline(input, line))
    lines.push_back(line);

  vector<Range> ranges = {{2026, 2026}};

  for (auto it = lines.rbegin(); it != lines.rend(); ++it) {

    stringstream words(*it);
    string word, sign;
    long long x, y = 0;
    bool isAdd = it->find("acc +") != string::npos;
    bool hasIf = it->find("if") != string::npos;

    if (isAdd)
      words >> word >> word >> word >> word >> x;
    else
      words >> word >> word >> x >> word >> word;
    if (hasIf)
      words >> word >> word >> sign >> y;

    // the line runs only for acc in [from, to]
    long long from = LLONG_MIN, to = LLONG_MAX;
    if (hasIf && sign == "<")
      to = y - 1;
    if (hasIf && sign == ">")
      from = y + 1;

    vector<Range> next;
    auto add = [&](long long lo, long long hi) {
      if (lo <= hi)
        next.push_back({lo, hi});
    };

    for (auto [lo, hi] : ranges) {
      // it ran: undo the whole range at once
      long long a = isAdd ? lo - x : x - hi;
      long long b = isAdd ? hi - x : x - lo;
      add(max(a, from), min(b, to));

      // it was skipped: keep the part failing the condition
      if (hasIf && sign == "<")
        add(max(lo, y), hi);
      if (hasIf && sign == ">")
        add(lo, min(hi, y));
    }

    // merge overlapping or touching ranges
    sort(next.begin(), next.end(),
         [](Range a, Range b) { return a.lo < b.lo; });
    ranges.clear();
    for (auto r : next) {
      if (!ranges.empty() && r.lo <= ranges.back().hi + 1)
        ranges.back().hi = max(ranges.back().hi, r.hi);
      else
        ranges.push_back(r);
    }
  }

  long long count = 0;
  for (auto [lo, hi] : ranges)
    count += hi - lo + 1;

  auto end = chrono::steady_clock::now();
  auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

  cout << "Number of location IDs: " << count << endl;
  cout << "Time: " << duration.count() << " ms" << endl;

  return 0;
}
