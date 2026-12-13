#include <iostream>

using namespace std;

int main() {

  string name = "Bro";
  int age = 21;
  string freePizzas[5] = {"Pizza1", "Pizza2", "Pizza3", "Pizza4", "Pizza5"};

  string *pName = &name;
  int *pAge = &age;
  string *pFreePizzas = freePizzas;

  cout << *pName << endl;
  cout << *pAge << endl;
  cout << *pFreePizzas << endl;

  return 0;
}