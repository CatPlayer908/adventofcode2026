import fs from "node:fs"

const input = fs.readFileSync("days/01/input.txt", "utf-8")

const ids = input.split("\n").map((id) => parseInt(id))

const idCount = new Map<number, number>()

ids.forEach((id) => {
    const existing = idCount.get(id)
    if(
        existing != undefined
    ){
        idCount.set(id, existing + 1)
    }
    else{
        idCount.set(id, 1)
    }
})

const idCountArray = Array.from(idCount)

idCountArray.sort((idCount1, idCount2) => idCount2[1] - idCount1[1])

const topX = idCountArray.slice(0, 3)
const mappedTopX = topX.map(i => i[0])
const multipliedTopX = mappedTopX.reduce((p, c) => p * c)

console.log(multipliedTopX)