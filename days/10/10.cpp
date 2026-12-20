#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// used when a tile can not be reached (small enough to never overflow)
const int FAR_AWAY = 1000000;

struct point {
  int x;
  int y;
};

struct mazeInfo {
  vector<point> robots;
  vector<point> shelters;
};

struct node {
  vector<int> positions; // position of every robot (always sorted)
  int g;                 // moves already made
  int f;                 // g + estimated remaining moves
};

// lowest f value comes first
struct compareNodes {
  bool operator()(const node &a, const node &b) const { return a.f > b.f; }
};

// allow vectors to be used as keys in unordered_map
struct VectorHash {
  size_t operator()(const vector<int> &v) const {
    size_t hash = 0;

    for (int value : v) {
      hash = hash * 1000003 + value;
    }

    return hash;
  }
};

// read all mazes from the input file
vector<vector<string>> readMazes(ifstream &input) {

  vector<vector<string>> mazes;
  vector<string> currentMaze;
  string line;

  while (getline(input, line)) {

    // remove Windows line ending
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }

    // check whether the line contains only whitespace
    bool emptyLine = true;

    for (char c : line) {
      if (c != ' ' && c != '\t') {
        emptyLine = false;
        break;
      }
    }

    if (emptyLine) {

      if (!currentMaze.empty()) {
        mazes.push_back(currentMaze);
        currentMaze.clear();
      }

    } else {
      currentMaze.push_back(line);
    }
  }

  if (!currentMaze.empty()) {
    mazes.push_back(currentMaze);
  }

  return mazes;
}

// find all robots and shelters
mazeInfo findRobotsShelters(const vector<string> &grid) {

  mazeInfo info;

  for (int y = 0; y < (int)grid.size(); y++) {
    for (int x = 0; x < (int)grid[y].size(); x++) {

      if (grid[y][x] == '@') {
        info.robots.push_back({x, y});
      }

      if (grid[y][x] == 'S') {
        info.shelters.push_back({x, y});
      }
    }
  }

  return info;
}

// walk outwards from one shelter and write down how many steps
// every tile is away from it (walls are respected)
vector<int> getWalkingDistances(const vector<string> &grid, point shelter) {

  int height = grid.size();
  int width = grid[0].size();

  vector<int> steps(width * height, FAR_AWAY);

  queue<int> toVisit;

  steps[shelter.y * width + shelter.x] = 0;
  toVisit.push(shelter.y * width + shelter.x);

  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  while (!toVisit.empty()) {

    int pos = toVisit.front();
    toVisit.pop();

    int x = pos % width;
    int y = pos / width;

    for (int d = 0; d < 4; d++) {

      int nx = x + dx[d];
      int ny = y + dy[d];

      if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
        continue;
      }

      if (grid[ny][nx] == '#') {
        continue;
      }

      int newPos = ny * width + nx;

      if (steps[newPos] == FAR_AWAY) {
        steps[newPos] = steps[pos] + 1;
        toVisit.push(newPos);
      }
    }
  }

  return steps;
}

// estimate the remaining moves using the cheapest robot-shelter assignment
// walkingDistances[s][tile] = steps from tile to shelter s
// the real answer can never be lower than this, so A* stays correct
int estimateMoves(const vector<int> &positions,
                  const vector<vector<int>> &walkingDistances) {

  int robotCount = positions.size();
  int shelterCount = walkingDistances.size();

  // each robot needs a different shelter
  int maskCount = 1 << shelterCount;

  vector<int> dp(maskCount, FAR_AWAY * 100);
  dp[0] = 0;

  // assign one shelter to each robot
  for (int r = 0; r < robotCount; r++) {

    vector<int> next(maskCount, FAR_AWAY * 100);

    for (int mask = 0; mask < maskCount; mask++) {

      if (dp[mask] >= FAR_AWAY * 100) {
        continue;
      }

      for (int s = 0; s < shelterCount; s++) {

        // shelter already assigned
        if (mask & (1 << s)) {
          continue;
        }

        int distance = walkingDistances[s][positions[r]];

        int newMask = mask | (1 << s);

        next[newMask] = min(next[newMask], dp[mask] + distance);
      }
    }

    dp = next;
  }

  int best = FAR_AWAY * 100;

  for (int value : dp) {
    best = min(best, value);
  }

  return best;
}


// estimate for part 2
// every instruction moves a robot by 1 tile at most, so we need at least as many
// instructions as the robot that is the furthest away from its closest shelter
int estimateBroadcastMoves(const vector<int> &positions,
                           const vector<vector<int>> &walkingDistances) {

  int worst = 0;

  for (int pos : positions) {

    int closest = FAR_AWAY;

    for (int s = 0; s < (int)walkingDistances.size(); s++) {
      closest = min(closest, walkingDistances[s][pos]);
    }

    worst = max(worst, closest);
  }

  return worst;
}

// send one instruction to ALL robots at once
// returns the new positions (sorted). Robots that can not move stay where they are
vector<int> moveAllRobots(const vector<int> &positions, int direction,
                          const vector<string> &grid, int width, int height) {

  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  int robotCount = positions.size();

  vector<int> newPositions = positions;

  // the robot in front has to move first, so the robots behind it can follow
  // positions are sorted, so for up/left we go forwards (smallest tile first)
  // and for down/right we go backwards (biggest tile first)
  for (int i = 0; i < robotCount; i++) {

    int r = i;

    if (direction == 1 || direction == 3) {
      r = robotCount - 1 - i;
    }

    int x = newPositions[r] % width;
    int y = newPositions[r] / width;

    int nx = x + dx[direction];
    int ny = y + dy[direction];

    // outside the maze
    if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
      continue;
    }

    // wall
    if (grid[ny][nx] == '#') {
      continue;
    }

    int newPos = ny * width + nx;

    // another robot is standing there
    bool occupied = false;

    for (int other = 0; other < robotCount; other++) {
      if (newPositions[other] == newPos) {
        occupied = true;
        break;
      }
    }

    if (occupied) {
      continue;
    }

    newPositions[r] = newPos;
  }

  sort(newPositions.begin(), newPositions.end());

  return newPositions;
}

// part 2: every instruction moves ALL robots at once
int solveMazeBroadcast(const vector<string> &grid, const mazeInfo &info) {

  int height = grid.size();
  int width = grid[0].size();

  int robotCount = info.robots.size();
  int shelterCount = info.shelters.size();

  if (robotCount == 0 || shelterCount < robotCount) {
    return -1;
  }

  // for every shelter: how far is every tile away from it
  vector<vector<int>> walkingDistances;

  for (point shelter : info.shelters) {
    walkingDistances.push_back(getWalkingDistances(grid, shelter));
  }

  // remember which tiles are shelters
  vector<bool> isShelter(width * height, false);

  for (point shelter : info.shelters) {
    isShelter[shelter.y * width + shelter.x] = true;
  }

  vector<int> startPositions;

  for (point robot : info.robots) {
    startPositions.push_back(robot.y * width + robot.x);
  }

  sort(startPositions.begin(), startPositions.end());

  priority_queue<node, vector<node>, compareNodes> openSet;

  unordered_map<vector<int>, int, VectorHash> distances;

  distances[startPositions] = 0;

  openSet.push({startPositions, 0,
                estimateBroadcastMoves(startPositions, walkingDistances)});

  while (!openSet.empty()) {

    node current = openSet.top();
    openSet.pop();

    // skip old entries
    if (current.g != distances[current.positions]) {
      continue;
    }

    // check if every robot is on a shelter
    bool finished = true;

    for (int pos : current.positions) {
      if (!isShelter[pos]) {
        finished = false;
        break;
      }
    }

    if (finished) {
      return current.g;
    }

    // try every instruction: up, down, left, right
    for (int d = 0; d < 4; d++) {

      vector<int> newPositions =
          moveAllRobots(current.positions, d, grid, width, height);

      // nobody could move, so nothing changed
      if (newPositions == current.positions) {
        continue;
      }

      int newDistance = current.g + 1;

      auto it = distances.find(newPositions);

      if (it == distances.end() || newDistance < it->second) {

        distances[newPositions] = newDistance;

        int estimate = estimateBroadcastMoves(newPositions, walkingDistances);

        openSet.push({newPositions, newDistance, newDistance + estimate});
      }
    }
  }

  // no solution found
  return -1;
}

// find the minimum number of moves for one maze
int solveMaze(const vector<string> &grid, const mazeInfo &info) {

  int height = grid.size();
  int width = grid[0].size();

  int robotCount = info.robots.size();
  int shelterCount = info.shelters.size();

  if (robotCount == 0 || shelterCount < robotCount) {
    return -1;
  }

  if (shelterCount > 20) {
    cerr << "Too many shelters for the assignment estimate." << endl;
    return -1;
  }

  // for every shelter: how far is every tile away from it
  vector<vector<int>> walkingDistances;

  for (point shelter : info.shelters) {
    walkingDistances.push_back(getWalkingDistances(grid, shelter));
  }

  // remember which tiles are shelters
  vector<bool> isShelter(width * height, false);

  for (point shelter : info.shelters) {
    isShelter[shelter.y * width + shelter.x] = true;
  }

  // turn the robot positions into single numbers
  // this makes checking and storing states easier
  vector<int> startPositions;

  for (point robot : info.robots) {
    startPositions.push_back(robot.y * width + robot.x);
  }

  // robots are all the same, so keep them sorted
  // (robot A on tile 5 and B on tile 9 is the same as the other way around)
  sort(startPositions.begin(), startPositions.end());

  priority_queue<node, vector<node>, compareNodes> openSet;

  // remember the best distance to each arrangement of robots
  unordered_map<vector<int>, int, VectorHash> distances;

  distances[startPositions] = 0;

  openSet.push({startPositions, 0, estimateMoves(startPositions, walkingDistances)});

  int dx[4] = {0, 0, -1, 1};
  int dy[4] = {-1, 1, 0, 0};

  while (!openSet.empty()) {

    node current = openSet.top();
    openSet.pop();

    // skip old entries
    if (current.g != distances[current.positions]) {
      continue;
    }

    // check if every robot is on a shelter
    // (two robots can never share a tile, so they are on different shelters)
    bool finished = true;

    for (int pos : current.positions) {
      if (!isShelter[pos]) {
        finished = false;
        break;
      }
    }

    if (finished) {
      return current.g;
    }

    // try moving each robot one step
    for (int r = 0; r < robotCount; r++) {

      int oldPos = current.positions[r];

      int x = oldPos % width;
      int y = oldPos / width;

      for (int d = 0; d < 4; d++) {

        int nx = x + dx[d];
        int ny = y + dy[d];

        // outside the maze
        if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
          continue;
        }

        // wall
        if (grid[ny][nx] == '#') {
          continue;
        }

        int newPos = ny * width + nx;

        // another robot is already on this tile
        bool occupied = false;

        for (int other = 0; other < robotCount; other++) {
          if (other != r && current.positions[other] == newPos) {
            occupied = true;
            break;
          }
        }

        if (occupied) {
          continue;
        }

        // create the new arrangement of robots
        vector<int> newPositions = current.positions;
        newPositions[r] = newPos;
        sort(newPositions.begin(), newPositions.end());

        int newDistance = current.g + 1;

        auto it = distances.find(newPositions);

        if (it == distances.end() || newDistance < it->second) {

          distances[newPositions] = newDistance;

          int estimate = estimateMoves(newPositions, walkingDistances);

          // a robot that can not reach any shelter means no solution here
          if (estimate >= FAR_AWAY) {
            continue;
          }

          openSet.push({newPositions, newDistance, newDistance + estimate});
        }
      }
    }
  }

  // no solution found
  return -1;
}

int main() {

  auto start = chrono::steady_clock::now();

  ifstream input("days/10/input.txt");

  if (!input.is_open()) {
    cerr << "Could not open input.txt" << endl;
    return 1;
  }

  vector<vector<string>> mazes = readMazes(input);
  input.close();

  long long multipliedPart1 = 1;
  long long multipliedPart2 = 1;

  for (int i = 0; i < (int)mazes.size(); i++) {

    mazeInfo info = findRobotsShelters(mazes[i]);

    int instructions = solveMaze(mazes[i], info);
    int broadcastInstructions = solveMazeBroadcast(mazes[i], info);

    if (instructions == -1 || broadcastInstructions == -1) {
      cerr << "No solution found for maze " << i + 1 << endl;
      return 1;
    }

    cout << "Maze " << i + 1 << ": " << instructions << " instructions, "
         << broadcastInstructions << " in broadcast mode" << endl;

    multipliedPart1 *= instructions;
    multipliedPart2 *= broadcastInstructions;
  }

  auto end = chrono::steady_clock::now();

  auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

  cout << "Part 1: " << multipliedPart1 << endl;
  cout << "Part 2: " << multipliedPart2 << endl;

  cout << "Time: " << duration.count() << " ms" << endl;

  return 0;
}