import fs from "node:fs";
import { get } from "node:http";

const input = fs.readFileSync("days/04/input.txt", "utf-8");

const timestamp = performance.now();

const barcodes = input.split("\n").map((i) => i.split(""));
const massiveBarcode = input.replaceAll("\n", "").split("")

let instructions = 0

function getInstructions(barcode: string[]): number {
  for ( let p = 1; p <= barcode.length; p++) {

    const positions = new Map<number, string>()

    let valid = true

    barcode.forEach((letter, i) => {
      if (letter === "?") return

      const pos = i % p // HERE IS WHERE THE MAGIC HAPPENS!!!!!

      if (positions.has(pos) && positions.get(pos) !== letter) {
        valid = false
      }

      positions.set(pos, letter)
    })
    if (valid) return p
  }
  return barcode.length
}

barcodes.forEach((barcode) => {
  const requiredInstructions = getInstructions(barcode)

  instructions += requiredInstructions
})

const massiveInstructions = getInstructions(massiveBarcode)

console.log("Minimum amount of instructions: " + instructions);
console.log("For one massive Barcode, minimum amount of instructions is: " + massiveInstructions)
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
