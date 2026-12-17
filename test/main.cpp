#include "DoubleLinkedList.hpp"

#include <iostream>

int main() {
  DoubleLinkedList<int> lst;
  lst.push_back(1);

  lst.print();
  std::cout << lst.remove(1) << "\n";
  lst.print();
}
