import fs from "node:fs"; //keine ahnung was das macht, wahrscheinlich um vom Filesystem das input.txt zu importieren

const input = fs.readFileSync("days/01/input.txt", "utf-8"); //importiert input.txt in utf-8

const ids = input.split("\n").map((id) => parseInt(id)); //teilt es in ein Array, bei Zeilenumbruch

const idCount = new Map<number, number>(); //eine Map, also ein Array mit Wertepaaren. Erste Zahl = ID, Zweite Zahl = Wie oft kommt diese ID vor

ids.forEach((id) => {
  //geht das Array Schritt für Schritt durch
  const existing = idCount.get(id); //existierende ID definieren (?)
  if (
    existing != undefined //Wenn diese ID bereits existiert, dann
  ) {
    idCount.set(id, existing + 1); //den Wert der Anzahl um 1 erhöhen
  } else {
    idCount.set(id, 1); //Wenn nicht, dann ist das die erste ID dieser Art, also 1
  }
});

const idCountArray = Array.from(idCount); //Stellt ein neues Array auf, in dem zu jeder ID ihre Anzahl zugewiesen wird

idCountArray.sort((idCount1, idCount2) => idCount2[1] - idCount1[1]); //Sortiert die IDs absteigend

const topX = idCountArray.slice(0, 3);
const mappedTopX = topX.map((i) => i[0]);
const multipliedTopX = mappedTopX.reduce((p, c) => p * c);

const leastX = idCountArray.slice(-3);
const mappedLeastX = leastX.map((i) => i[0]);
const multipliedLeastX = mappedLeastX.reduce((p, c) => p * c);

console.log("Multiplied Top X: " + multipliedTopX); //Output in console

console.log("Multiplied Least X: " + multipliedLeastX); //Output in console