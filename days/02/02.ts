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

console.log("Distance: " + abspos);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
