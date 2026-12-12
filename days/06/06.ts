import fs from "node:fs";

const input = fs.readFileSync("days/06/input.txt", "utf-8");

const timestamp = performance.now();

const instructions = input.split("\n").map((i) => i.split(/[-,]/gm));

// create a map where each light ID points to an array of its connected lights
const connections = new Map<string, string[]>();

//step 1: determine connections
instructions.forEach((instruction) => {
  const light = instruction[0]!; //current light
  const connectedLights = instruction.slice(1); //all other connected lights

  if (!connections.has(light)) {
    //if this light isnt in the connections
    connections.set(light, []); //then put it there
  }

  connectedLights.forEach((connectedLight) => {
    if (!connections.has(connectedLight)) {
      //if this connected light isnt in the list of connections
      connections.set(connectedLight, []); //then put it there
    }

    if (!connections.get(light)!.includes(connectedLight)) {
      //if this connection doesnt already exist
      connections.get(light)!.push(connectedLight); //add the connected light to the current lights neighbors
    }
    if (!connections.get(connectedLight)!.includes(light)) {
      //if the reverse connection doesnt already exist
      connections.get(connectedLight)!.push(light); //add the current light to the connected lights neighbors
    }
  });
});

//step 2: find corners
const corners: string[] = []; //array of all corner lights

connections.forEach((neighbors, light) => {
  if (neighbors.length == 2) {
    //a corner has exactly two connected neighbors
    corners.push(light); //add this light to the corners array
  }
});

//step 3: walk
const visited = new Set<string>(); //a set of all lights already visited
let currentLight = corners[0]!; //start at the first corner
let previousLight: string | null = null; //at the first light, there is no previous light

while (true) {
  visited.add(currentLight); //mark the current light as visited

  const neighbors = connections.get(currentLight)!; //neighbors are all connections of this current light

  //all unvisited neighbors are called available neighbors
  const availableNeighbors = neighbors.filter(
    (light) => !visited.has(light)
  );

  //sort candidates for next step by the number of unvisited neighbors they have
  availableNeighbors.sort((a, b) => {
    const destinationsA = connections.get(a)!
      .filter((light) => !visited.has(light)).length;

    const destinationsB = connections.get(b)!
      .filter((light) => !visited.has(light)).length;

    return destinationsA - destinationsB;
  });

  //if multiple candidates have the same amount of unvisited neighbors, detect a square that is formed by the previous light and the possible next light
  if (availableNeighbors.length > 1 && previousLight !== null) {
    const first = availableNeighbors[0]!;
    const second = availableNeighbors[1]!;

    const firstCommon = connections.get(previousLight)!
      .filter((light) => connections.get(first)!.includes(light));

    const secondCommon = connections.get(previousLight)!
      .filter((light) => connections.get(second)!.includes(light));

    //if the most plausible candidate forms a square, choose the alternative
    if (
      connections.get(first)!.filter((light) => !visited.has(light)).length ===
        connections.get(second)!.filter((light) => !visited.has(light)).length &&
      firstCommon.length > 1
    ) {
      previousLight = currentLight;
      currentLight = second;
    } else {
      previousLight = currentLight;
      currentLight = first;
    }
  } else if (availableNeighbors.length > 0) {
    previousLight = currentLight;
    currentLight = availableNeighbors[0]!;
  } else {
    break;
  }
}

const visitedArray = Array.from(visited);
const middleIndex = Math.floor(visitedArray.length / 2);
const middleLight = visitedArray[middleIndex];

console.log("Middle light:", middleLight);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");