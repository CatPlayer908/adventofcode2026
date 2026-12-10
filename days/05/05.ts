import fs from "node:fs";

const input = fs.readFileSync("days/05/input.txt", "utf-8");

const timestamp = performance.now();

const instructions = input.split(" ");
let currentValue = 0;
const reached = new Set<number>([0]); //reached is a set of every number that has been found so far
const todo: number[] = [0] //todo is like reached, but there are still buttons that can be pressed onto this number

while (todo.length > 0) { //keep going until there is no untested number
  const value = todo.pop()!; //take one item off the todo list, and todo is never undefined ( checked in while() )

  instructions.forEach((button) => { //try every button for every number
    currentValue = value; //reset it so it doesn't stack
    press(button); //guess what this does

    if (currentValue <= 9999 && !reached.has(currentValue)) { //make sure it's not more than 4 digits, and the number isn't on the reached list yet
      reached.add(currentValue); //add to reached
      todo.push(currentValue); //add to todo
    }
  });
}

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
  "Sum of every up to 4 digit number possible: " + sumValue,
  
);
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
