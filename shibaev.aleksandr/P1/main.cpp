#include "sign-counter.hpp"
#include <exception>
#include <iostream>

int main()
{
  shibaev::SignCounter counter;
  shibaev::ISeqProperty& property = counter;
  int value = 0;
  try {
    while ((std::cin >> value) && (value != 0)) {
      property(value);
    }

    if (!std::cin) {
      std::cerr << "Incorrect input" << '\n';
      return 1;
    }

    std::cout << property() << '\n';
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 2;
  }
  return 0;
}
