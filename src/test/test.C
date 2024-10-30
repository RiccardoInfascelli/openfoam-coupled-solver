#include <iostream>

class test {
public:
  void print_hello() { std::cout << "Hello, world!" << std::endl; }
};

int main() {
  test t;
  t.print_hello();
  return 0;
}