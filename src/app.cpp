#include "app.h"

#include <iostream>

void App::onReady() { std::cout << "app becomes ready" << std::endl; }

void App::onQuit() { std::cout << "app quits" << std::endl; }
