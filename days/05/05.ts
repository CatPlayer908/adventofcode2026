import fs from "node:fs";

const input = fs.readFileSync("days/05/input.txt", "utf-8");

const timestamp = performance.now();

const instructions = ["", ...input.trim().split(/\s+/)];;
let currentValue = 0;
const reached = new Set<number>();

instructions.forEach((first) => {
  instructions.forEach((second) => {
    instructions.forEach((third) => {
      currentValue = 0;
      press(first)
      press(second)
      press(third)
      reached.add(currentValue)
    });
  });
});

function press(instruction: string) {
  if (/^\[\d\]$/.test(instruction)) {
    //test for append
    currentValue = append(parseInt(/\d/.exec(instruction)![0]));
  }

  if (/^\[\*\d\]$/.test(instruction)) {
    //test for multiply
    currentValue = multiply(parseInt(/\d/.exec(instruction)![0]));
  }

  if (/^\[\/\d\]$/.test(instruction)) {
    //test for divide
    currentValue = divide(parseInt(/\d/.exec(instruction)![0]));
  }

  if (/^\[\d->\d\]$/.test(instruction)) {
    //test for replace
    const m = /\[(\d)->(\d)\]/.exec(instruction)!; // capture groups: m[1] and m[2]
    currentValue = replace(m[1]!, m[2]!);
  }

  if (/\[oct]/.test(instruction)) {
    //test for oct
    currentValue = oct();
  }

  if (/\[bksp\]/.test(instruction)) {
    //test for backspace
    currentValue = bksp();
  }
}

function append(instruction: number) {

  return parseInt(`${currentValue}${instruction}`)
}

function multiply(instruction: number) {
  return currentValue * instruction;
}

function divide(instruction: number) {
  return Math.floor(currentValue / instruction);
}

function replace(searchValue: string, replaceValue: string) {
  return parseInt(
    currentValue.toString().replaceAll(searchValue, replaceValue),
  );
}

function oct() {
  return parseInt(currentValue.toString(8));
}

function bksp() {
  return Math.floor(currentValue / 10);
}

function sumValues() {}

let sumValue = 0
reached.forEach((n) => (sumValue += n))

console.log(
  "Sum of every number reachable in at most 3 button presses: " + sumValue,
);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
