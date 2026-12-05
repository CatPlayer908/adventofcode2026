import fs from "node:fs";

const input = fs.readFileSync("days/02/input.txt", "utf-8");

const timestamp = performance.now();

const path = input.split("");
const pattern = "roygbv";
const initPos = "r";

let abspos = pattern.indexOf(initPos);

path.forEach((dest) => {
  let pos = abspos % pattern.length;

  let dist = pattern.indexOf(dest) - pos;
  if (dist <= 0) {
    dist += pattern.length;
  }

  abspos += dist;
});

//part 2

const maxPath = path.sort((a, b) => {
  if (pattern.indexOf(a) == 0) {
    return -1;
  }
  if (pattern.indexOf(b) == 0) {
    return 1;
  }
  return pattern.indexOf(b) - pattern.indexOf(a);
});

let maxDist = pattern.indexOf(initPos);

maxPath.forEach((dest) => {
  let pos = maxDist % pattern.length;

  let dist = pattern.indexOf(dest) - pos;
  if (dist <= 0) {
    dist += pattern.length;
  }

  maxDist += dist;
});

console.log("Distance: " + abspos);
console.log("Rearranged for maximum distance: " + maxDist);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
