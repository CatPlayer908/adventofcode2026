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
let pathCurrentLight = corners[0]!; //start at the first corner
let previousLight: string | null = null; //at the first light, there is no previous light

while (true) {
  visited.add(pathCurrentLight); //mark the current light as visited

  const neighbors = connections.get(pathCurrentLight)!; //neighbors are all connections of this current light

  //all unvisited neighbors are called available neighbors
  const availableNeighbors = neighbors.filter((light) => !visited.has(light));

  //sort candidates for next step by the number of unvisited neighbors they have
  availableNeighbors.sort((a, b) => {
    const destinationsA = connections
      .get(a)!
      .filter((light) => !visited.has(light)).length;

    const destinationsB = connections
      .get(b)!
      .filter((light) => !visited.has(light)).length;

    return destinationsA - destinationsB;
  });

  //if multiple candidates have the same amount of unvisited neighbors, detect a square that is formed by the previous light and the possible next light
  if (availableNeighbors.length > 1 && previousLight !== null) {
    const first = availableNeighbors[0]!;
    const second = availableNeighbors[1]!;

    const firstCommon = connections
      .get(previousLight)!
      .filter((light) => connections.get(first)!.includes(light));

    const secondCommon = connections
      .get(previousLight)!
      .filter((light) => connections.get(second)!.includes(light));

    //if the most plausible candidate forms a square, choose the alternative
    if (
      connections.get(first)!.filter((light) => !visited.has(light)).length ===
        connections.get(second)!.filter((light) => !visited.has(light))
          .length &&
      firstCommon.length > 1
    ) {
      previousLight = pathCurrentLight;
      pathCurrentLight = second;
    } else {
      previousLight = pathCurrentLight;
      pathCurrentLight = first;
    }
  } else if (availableNeighbors.length > 0) {
    previousLight = pathCurrentLight;
    pathCurrentLight = availableNeighbors[0]!;
  } else {
    break;
  }
}

//part 2
const cameFrom = new Map<string, string>();
const queue: string[] = ["1"];

cameFrom.set("1", "1");

while (queue.length > 0) {
  const currentLight = queue.shift()!;
  const neighbors = connections.get(currentLight)!;

  neighbors.forEach((neighbor) => {
    if (!cameFrom.has(neighbor)) {
      cameFrom.set(neighbor, currentLight);
      queue.push(neighbor);
    }
  });

  if (currentLight === "2") {
    break;
  }
}

// step 2: reconstruct the path from light 1 to light 2
const path: string[] = [];
let currentLight = "2";

while (currentLight !== "1") {
  path.push(currentLight);
  currentLight = cameFrom.get(currentLight)!;
}

path.push("1");
path.reverse();

console.log(path);

function getDistances(start: string): Map<string, number> {
  const distances = new Map<string, number>();
  const queue: string[] = [start];

  distances.set(start, 0);

  while (queue.length > 0) {
    const current = queue.shift()!;
    const neighbors = connections.get(current)!;

    neighbors.forEach((neighbor) => {
      if (!distances.has(neighbor)) {
        distances.set(neighbor, distances.get(current)! + 1);
        queue.push(neighbor);
      }
    });
  }

  return distances;
}

// Part 2

const gridSize = Math.sqrt(connections.size);
const edgeLength = gridSize - 1;

// Find two adjacent corners
const cornerA = corners[0]!;
const distancesA = getDistances(cornerA);

const cornerB = corners.find(
  (corner) => corner !== cornerA &&
    distancesA.get(corner) === edgeLength
)!;

const distancesB = getDistances(cornerB);

// Calculate coordinates relative to our two corners
const coordinates = new Map<string, [number, number]>();

connections.forEach((neighbors, light) => {
  const dA = distancesA.get(light)!;
  const dB = distancesB.get(light)!;

  const x = (dA - dB + edgeLength) / 2;
  const y = dA - x;

  coordinates.set(light, [x, y]);
});

type Point = [number, number];

const transforms: ((p: Point) => Point)[] = [
  ([x, y]) => [x, y],
  ([x, y]) => [x, -y],
  ([x, y]) => [-x, y],
  ([x, y]) => [-x, -y],
  ([x, y]) => [y, x],
  ([x, y]) => [y, -x],
  ([x, y]) => [-y, x],
  ([x, y]) => [-y, -x],
];

const targets = new Map<string, Point>([
  ["1", [47, 30]],
  ["2", [29, 59]],
  ["3", [56, 35]],
]);

const p1 = coordinates.get("1")!;
const p2 = coordinates.get("2")!;
const p3 = coordinates.get("3")!;

const q1 = targets.get("1")!;
const q2 = targets.get("2")!;
const q3 = targets.get("3")!;

let correctTransform: ((p: Point) => Point) | undefined;
let offsetX = 0;
let offsetY = 0;

for (const transform of transforms) {
  const t1 = transform(p1);
  const t2 = transform(p2);
  const t3 = transform(p3);

  const dx = q1[0] - t1[0];
  const dy = q1[1] - t1[1];

  if (
    t2[0] + dx === q2[0] &&
    t2[1] + dy === q2[1] &&
    t3[0] + dx === q3[0] &&
    t3[1] + dy === q3[1]
  ) {
    correctTransform = transform;
    offsetX = dx;
    offsetY = dy;
    break;
  }
}

if (!correctTransform) {
  throw new Error("Could not determine grid orientation!");
}

// Calculate the final coordinates of light 2026
const p2026 = coordinates.get("2026")!;
const oriented = correctTransform(p2026);

const answerX = oriented[0] + offsetX;
const answerY = oriented[1] + offsetY;

console.log("Light 2026:", answerX, answerY);

const visitedArray = Array.from(visited);
const middleIndex = Math.floor(visitedArray.length / 2);
const middleLight = visitedArray[middleIndex];

console.log("Middle light:", middleLight);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");