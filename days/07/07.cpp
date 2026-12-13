#include <chrono>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

enum class instructionType { absolute, relative, between };

struct coordinate {
  int x;
  int y;
};

struct locationInstruction {
  string name;

  instructionType type;

  coordinate coordinates; // for absolute coordinates

  string refA; // for relative or between
  string refB; // for between

  coordinate offset; // for relative coordinates
};

unordered_map<string, locationInstruction> locations;

coordinate getCoordinates(const string &name) {

  const locationInstruction &loc =
      locations.at(name); // find instruction belonging to this location

  coordinate result{}; // result that will be returned

  // case 1: absolute coordinates
  if (loc.type == instructionType::absolute) {
    result = loc.coordinates;
  }
  // case 2: relative coordinates
  else if (loc.type == instructionType::relative) {
    // resolve what it is relative to
    coordinate base = getCoordinates(loc.refA);
    // apply offset
    result.x = base.x + loc.offset.x;
    result.y = base.y + loc.offset.y;
  }
  // case 3: between two locations
  else if (loc.type == instructionType::between) {
    // resolve both locations
    coordinate a = getCoordinates(loc.refA);
    coordinate b = getCoordinates(loc.refB);

    // calculate midpoint
    result.x = (a.x + b.x) / 2;
    result.y = (a.y + b.y) / 2;
  }

  return result;
}

auto start = chrono::steady_clock::now();

int main() {

  ifstream input("days/07/input.txt");

  if (!input.is_open()) {
    cout << "Could not open input.txt" << endl;
    return 1;
  }

  vector<string> instructions;
  string line;

  while (getline(input, line)) {
    instructions.push_back(line);
  }

  input.close();

  regex absolutePattern(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$)");

  regex relativePattern(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$)");

  regex betweenPattern(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$)");

  /* for (string instruction : instructions) {
  *  cout << instruction << endl;
  } */

  for (const string &line : instructions) {

    smatch match;
    locationInstruction location{};

    // absolute
    if (regex_match(line, match, absolutePattern)) {

      location.name = match[1].str();
      location.type = instructionType::absolute;

      location.coordinates.x = stoi(match[2].str());
      location.coordinates.y = stoi(match[3].str());
    }

    // relative
    else if (regex_match(line, match, relativePattern)) {

      location.name = match[1].str();
      location.type = instructionType::relative;

      location.offset.x = stoi(match[2].str());
      location.offset.y = stoi(match[3].str());

      location.refA = match[4].str();
    }

    // between
    else if (regex_match(line, match, betweenPattern)) {

      location.name = match[1].str();
      location.type = instructionType::between;

      location.refA = match[2].str();
      location.refB = match[3].str();
    }

    else {
      cerr << "Unrecognised instruction: " << line << endl;
      continue;
    }

    locations[location.name] = location;
  }

  coordinate shovel = getCoordinates("SHOVEL");

  cout << "Coordinates of SHOVEL: " << shovel.x << ", " << shovel.y << endl;

  auto end = chrono::steady_clock::now();

  auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

  cout << "Time: " << duration.count() << " ms" << endl;

  return 0;
}