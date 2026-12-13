#include <iostream>

using namespace std;

int main() {
  cout << "Enter a value: ";
  int value;
  cin >> value;

  if(value == 0){
    cout << "NaN" << endl;
    return 1;
  }

  cout << value << endl;

  return 0;
}