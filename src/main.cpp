#include <Windows.h>

#include <iostream>
#include <stdexcept>

#include "runtime.h"

int main() {
  try {
    Runtime runtime("LearnWinClass");

    runtime.run();

    return 0;
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';

    return 1;
  }
}
