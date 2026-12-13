#include <iostream>

int main() {
  int a = 1;
  int b = 2;
  int swap = 0;

  swap = a;
  a = b;
  b = swap;

  std::cout << a <<std::endl;

  return 0;
}