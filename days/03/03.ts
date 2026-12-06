import fs from "node:fs";

type Vector = [number,number]

const input = fs.readFileSync("days/03/input.txt", "utf-8");

const timestamp = performance.now();

const forest = input.split("\n").map((i) => i.split("")); //twodimensional Array!!! position of a tree defined by row (y) and cell (x)

const tree = "#";
const ground = ".";

let squareCount = 0;

forest.forEach((row, y) => {
  //from Array forest, repeat for every row (y coordinate of the tree)

  row.forEach((cell, x) => {
    //from Array row, read x value for every cell

    row.forEach((cell2, x2) => {
      //from Array row, read x value for every cell again (so for every cell, read x of every other cell)

      if (cell == tree && cell2 == tree) {
        //if both are trees...

        if (x2 >= x && x2 != x) {
          //and second tree is bigger than first tree (to avoid negative values / doubling) AND not comparing a tree to itself

          let dist = x2 - x; //then calculate distance

          // console.log(dist)

          if (y + dist < forest.length && x + dist < forest.length) {
            //first make sure that y + dist and x + dist arent undefined
            if (
              forest[y + dist]![x] == tree &&
              forest[y + dist]![x + dist] == tree
            ) {
              //check that the two remaining cells below are also trees
              // console.log("this is a square")
              squareCount++;
            }
          }
        }
      }
    });
  });
});

//part 2

let rotatedSquareCount = 0;

const trees:Vector[] = []; //new twodimensional array, every # gets a [x, y] array

forest.forEach((row, y) => {
  row.forEach((cell, x) => {
    if (cell == tree) {
      trees.push([x, y]); //assign [x, y] to every #
    }
  });
});

//now a vector AB (vAB) will be calculated from every # to every other #

trees.forEach((A, i) => {
    trees.forEach((B, j) => {
        if (i >= j) return //skip pairs that have already been checked, as well as a zero-element (from A to A)
        
        const vAB:Vector = [
            B[0] - A[0], //x coordinate of B minus x coordinate of A
            B[1] - A[1] //y coordinate of B minus y coordinate of A
        ]
        
        const normal:Vector = [-vAB[1], vAB[0]];

        if (normal[1] <= 0) return

        const C:Vector = [
            B[0] + normal[0],
            B[1] + normal[1]
        ]; //point C = B + normal

        if(forest[C[1]] != undefined && forest[C[1]]![C[0]] == tree) {
            
            // console.log("there is a tree at C")

            const D:Vector = [
            A[0] + normal[0],
            A[1] + normal[1],
            ] //point D = A + normal

            if(forest[D[1]] != undefined && forest[D[1]]![D[0]] == tree) {
                rotatedSquareCount++
            }
        }

        // console.log(A, B, C, D)
    })
})

console.log("Amount of squares: " + squareCount);
console.log("Amount of rotated Squares: " + rotatedSquareCount)
console.log("Time: " + (performance.now() - timestamp).toFixed(2) + " ms");
