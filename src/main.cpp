#include <windows.h>

#include <iostream>
#include <stdexcept>

#include "app.h"
#include "runtime.h"

int main() {
  try {
    App app{};

    Runtime runtime{"LearnWinClass", "mainWinTitle"};

    runtime.Run(app);

    return 0;
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';

    return 1;
  }
}
