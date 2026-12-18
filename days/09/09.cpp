#include <chrono>
#include <fstream>
#include <iostream>
#include <utility>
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

bool hasPrematureLoop(const vector<string> &grid,
                      const vector<vector<vector<char>>> &candidates,
                      int height, int width) {
  // temp grid containing all current known tiles
  vector<string> partialGrid = grid;

  int totalTraceTiles = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      if (grid[y][x] != '#') {
        totalTraceTiles++;
      }

      // candidate list with exactly one resolved shape
      if (grid[y][x] == '.' && candidates[y][x].size() == 1) {
        partialGrid[y][x] = candidates[y][x][0];
      }
    }
  }

  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  vector<vector<bool>> visited(height, vector<bool>(width, false));

  // find connected groups of currently assigned tiles
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      if (partialGrid[y][x] == '#' || partialGrid[y][x] == '.' ||
          visited[y][x]) {
        continue;
      }

      vector<pair<int, int>> stack;

      stack.push_back({x, y});
      visited[y][x] = true;

      int componentSize = 0;
      bool closed = true;

      while (!stack.empty()) {

        auto current = stack.back();
        stack.pop_back();

        int cx = current.first;
        int cy = current.second;

        componentSize++;

        int connections = 0;

        for (int d = 0; d < 4; d++) {

          int nx = cx + dx[d];
          int ny = cy + dy[d];

          if (!connects(partialGrid[cy][cx], dx[d], dy[d])) {
            continue;
          }

          // a connection must lead to an assigned reciprocal neighbor
          if (nx < 0 || nx >= width || ny < 0 || ny >= height ||
              partialGrid[ny][nx] == '#' || partialGrid[ny][nx] == '.' ||
              !connects(partialGrid[ny][nx], -dx[d], -dy[d])) {

            closed = false;
            continue;
          }

          connections++;

          if (!visited[ny][nx]) {
            visited[ny][nx] = true;
            stack.push_back({nx, ny});
          }
        }

        // every tile needs exactly two connections
        if (connections != 2) {
          closed = false;
        }
      }

      // complete loop exists but other traces exist
      if (closed && componentSize < totalTraceTiles) {
        return true;
      }
    }
  }

  return false;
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
  case '|':
    return 2;
  case '-':
    return 3;
  case 'F':
    return 5;
  case '7':
    return 7;
  case 'L':
    return 11;
  case 'J':
    return 13;
  default:
    return 0;
  }
}

void explore(const vector<string> &grid, vector<vector<bool>> &visited, int x,
             int y, int width, int height) {
  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};
  visited[y][x] = true;

  for (int d = 0; d < 4; d++) {
    int nx = x + dx[d];
    int ny = y + dy[d];

    if (nx >= 0 && ny >= 0 && nx < width && ny < height &&
        connects(grid[y][x], dx[d], dy[d]) &&
        connects(grid[ny][nx], -dx[d], -dy[d]) && !visited[ny][nx]) {

      explore(grid, visited, nx, ny, width, height);
    }
  }
}

int countComponents(const vector<string> &grid, int height,
                    int width) { // a component is a seperate network

  vector<vector<bool>> visited(height, vector<bool>(width, false));
  int components = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      if (grid[y][x] != '#' && !visited[y][x]) {

        components++;

        explore(grid, visited, x, y, width, height);
      }
    }
  }

  return components;
}

bool isValidLoop(const vector<string> &grid, int height, int width) {

  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      if (grid[y][x] == '#') {
        continue;
      }

      int connectionsCount = 0;

      for (int d = 0; d < 4; d++) {

        int nx = x + dx[d];
        int ny = y + dy[d];

        if (nx >= 0 && ny >= 0 && nx < width && ny < height) {
          if (connects(grid[y][x], dx[d], dy[d]) &&
              (connects(grid[ny][nx], -dx[d], -dy[d]))) {
            connectionsCount++;
          }
        }
      }

      if (connectionsCount != 2) {
        return false;
      }
    }
  }
  return true;
}

bool propagateCandidates(const vector<string> &grid,
                         vector<vector<vector<char>>> &candidates, int height,
                         int width) {
  bool changed = true;

  while (changed) {
    changed = false;

    auto nextCandidates = candidates;

    // define directions
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {

        if (grid[y][x] != '.') {
          continue;
        }
        nextCandidates[y][x].clear();

        // test every possible shape
        for (char candidate : candidates[y][x]) {

          bool valid = true;

          // check all 4 neighbors
          for (int d = 0; d < 4; d++) {

            int nx = x + dx[d];
            int ny = y + dy[d];

            bool currentConnects = connects(candidate, dx[d], dy[d]);

            // outside of grid
            if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
              if (currentConnects) {
                valid = false;
              }
            } else if (grid[ny][nx] == '#') {
              if (currentConnects) {
                valid = false;
              }
            }

            // another damaged tile
            else if (grid[ny][nx] == '.') {

              bool hasSupport = false;

              for (char neighborCandidate : candidates[ny][nx]) {

                bool neighborConnects =
                    connects(neighborCandidate, -dx[d], -dy[d]);

                if (currentConnects == neighborConnects) {
                  hasSupport = true;
                  break;
                }
              }
              if (!hasSupport) {
                valid = false;
              }
            }

            // already known trace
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
    // did anything change
    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        if (nextCandidates[y][x] != candidates[y][x]) {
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

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (grid[y][x] == '.' && candidates[y][x].empty()) {
        return false;
      }
    }
  }
  return true;
}

bool solve(const vector<string> &grid, vector<vector<vector<char>>> &candidates,
           int height, int width) {
  // eliminate impossible candidates
  if (!propagateCandidates(grid, candidates, height, width)) {
    return false;
  }
  // Reject branches that have already formed a separate closed loop.
  if (hasPrematureLoop(grid, candidates, height, width)) {
    return false;
  }

  // find an unresolved tile with the fewest candidates
  int bestX = -1;
  int bestY = -1;
  int fewest = 7;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (grid[y][x] == '.' && candidates[y][x].size() > 1 &&
          candidates[y][x].size() < fewest) {

        bestX = x;
        bestY = y;
        fewest = candidates[y][x].size();
      }
    }
  }

  // no unresolved tiles remain, validate board
  if (bestX == -1) {
    vector<string> completedGrid = grid;

    for (int y = 0; y < height; y++) {
      for (int x = 0; x < width; x++) {
        if (grid[y][x] == '.') {
          if (candidates[y][x].size() != 1) {
            return false;
          }
          completedGrid[y][x] = candidates[y][x][0];
        }
      }
    }
    return isValidLoop(completedGrid, height, width) &&
           countComponents(completedGrid, height, width) == 1;
  }

  // try every possible shape at tile
  for (char shape : candidates[bestY][bestX]) {
    auto nextCandidates = candidates;

    // guess
    nextCandidates[bestY][bestX] = {shape};

    // try solve resulting puzzle
    if (solve(grid, nextCandidates, height, width)) {
      candidates = nextCandidates;
      return true;
    }
  }
  // everything led to a dead end
  return false;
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

  while (getline(input, line)) {
    if (!line.empty()) {
      grid.push_back(line);
    }
  }

  input.close();

  int height = grid.size();
  int width = grid[0].size();

  // Initialize candidate lists.
  vector<vector<vector<char>>> candidates(height, vector<vector<char>>(width));

  vector<char> allShapes = {'|', '-', 'F', '7', 'L', 'J'};

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      candidates[y][x] = allShapes;
    }
  }

  // Measure the complete solver.
  auto startSolver = chrono::steady_clock::now();

  bool solved = solve(grid, candidates, height, width);

  auto endSolver = chrono::steady_clock::now();

  cout << "Solver: "
       << chrono::duration_cast<chrono::milliseconds>(endSolver - startSolver)
              .count()
       << " ms" << endl;

  if (!solved) {
    cerr << "No solution found." << endl;
    return 1;
  }

  cout << "Solution found!" << endl;

  // count remaining possibilities
  int unresolved = 0;
  int totalOptions = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (grid[y][x] == '.') {
        if (candidates[y][x].size() > 1) {
          unresolved++;
        }

        totalOptions += candidates[y][x].size();
      }
    }
  }

  cout << "Unresolved tiles: " << unresolved << endl;
  cout << "Remaining candidate options: " << totalOptions << endl;

  int known = 0;
  int damaged = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (grid[y][x] == '.') {
        damaged++;
      } else if (grid[y][x] != '#') {
        known++;
      }
    }
  }

  cout << "Known trace tiles: " << known << endl;
  cout << "Damaged tiles: " << damaged << endl;

  // print time
  long totalTime = 0;

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      char tile = grid[y][x];

      if (tile == '.' && candidates[y][x].size() == 1) {
        tile = candidates[y][x][0];
      }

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