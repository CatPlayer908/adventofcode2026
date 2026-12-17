#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

bool connects(char tile, int dx, int dy) {

  switch (tile) {

  case '|':
    return dx == 0;

  case '-':
    return dy == 0;

  case 'F':
    return (dx == 1 && dy == 0) || (dx == 0 && dy == 1);

  case '7':
    return (dx == -1 && dy == 0) || (dx == 0 && dy == 1);

  case 'L':
    return (dx == 1 && dy == 0) || (dx == 0 && dy == -1);

  case 'J':
    return (dx == -1 && dy == 0) || (dx == 0 && dy == -1);

  default:
    return false;
  }
}

bool canConnectTo(char neighbor, int dx, int dy) {
  if (neighbor == '#') {
    return false;
  }
  if (neighbor == '.') {
    return true;
  }
  return connects(neighbor, -dx, -dy);
}

int baseTime(char tile) {
  switch (tile) {
    case '|': return 2;
    case '-': return 3;
    case 'F': return 5;
    case '7': return 7;
    case 'L': return 11;
    case 'J': return 13;
    default: return 0;
  }
}

int main() {

  auto start = chrono::steady_clock::now();

  ifstream input("days/09/input.txt");
  if (!input.is_open()) {
    cerr << "Could not open input.txt" << endl;
    return 1;
  }

  vector<string> grid;
  string line;

  // create a grid
  while (getline(input, line)) {
    if (!line.empty()) {
      grid.push_back(line);
    }
  }
  input.close();

  // access dimensions
  int height = grid.size();
  int width = grid[0].size();

  int x = 0;
  int y = 0;

  vector<char> possibilities = {'|', '-', 'F', '7', 'L', 'J'};

  vector<vector<vector<char>>> candidates(
      height,
      vector<vector<char>>(width)); // each tile gets its own candidate list
  vector<char> allShapes = {'|', '-', 'F', '7', 'L', 'J'};
  candidates[y][x] = allShapes;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      candidates[y][x] = allShapes;
    }
  }

  // define directions
  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  bool changed = true;
  while (changed) {

    changed = false;

    auto nextCandidates = candidates;

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {

        if (grid[y][x] != '.') {
          continue;
        }
        nextCandidates[y][x].clear();

        //test every possible shape
        for (char candidate : candidates[y][x]) {
          
          bool valid = true;

          //check all 4 neighbors
          for (int d = 0; d < 4; d++) {

            int nx = x + dx[d];
            int ny = y + dy[d];

            bool currentConnects = connects(candidate, dx[d], dy[d]);

            //outside of grid
            if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
              if (currentConnects) {
                valid = false;
              }
            }
            else if (grid[ny][nx] == '#') {
              if (currentConnects) {
                valid = false;
              }
            }
            
            //another damaged tile
            else if (grid[ny][nx] == '.') {

              bool hasSupport = false;

              for (char neighborCandidate : candidates[ny][nx]) {

                bool neighborConnects = connects (neighborCandidate, -dx[d], -dy[d]);

                if (currentConnects == neighborConnects) {
                  hasSupport = true;
                  break;
                }
              }
              if (!hasSupport) {
                valid = false;
              }
            }

            //already known trace
            else {
              
              bool neighborConnects = connects(grid[ny][nx], -dx[d], -dy[d]);

              if (currentConnects != neighborConnects) {
                valid = false;
              }
            }

            if (!valid) {
              break;
            }
          }

          if (valid) {
            nextCandidates[y][x].push_back(candidate);
          }
        }
      }
    }
    //did anything change
    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        if (nextCandidates[y][x].size() != candidates[y][x].size()) {
          changed = true; 
        }
      }
    }
/*    cout << "\nRepaired board:\n";

    int resolved = 0;
    int unresolved = 0;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            if (grid[y][x] == '.') {

                if (candidates[y][x].size() == 1) {
                    cout << candidates[y][x][0];
                    resolved++;
                }
                else {
                    cout << '.';
                    unresolved++;
                }

            }
            else {
                cout << grid[y][x];
            }

        }

        cout << endl;
    }

    cout << "\nResolved: " << resolved << endl;
    cout << "Unresolved: " << unresolved << endl;*/
    candidates = nextCandidates;
  }
  
  long totalTime = 0;
  int resolved = 0;
  int unresolved = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      char tile = grid[y][x];

      if (tile == '.') {
        if (candidates[y][x].size() == 1) {
          tile = candidates[y][x][0];
          resolved++;
        }
        else {
          unresolved++;
          continue;
        }
      }

      //calculate printing time
      int base = baseTime(tile);

      if (base > 0) {
        int positionFactor = 1 + y + (1000 * x);

        totalTime += base * positionFactor;
      }
    }
  }

  auto end = chrono::steady_clock::now();
  auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

  cout << "Time to print motherboard: " << totalTime << " microseconds" << endl;
  cout << "Time: " << duration.count() << " ms" << endl;

  return 0;
}