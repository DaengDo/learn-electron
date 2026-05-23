#include "app.h"

#include <iostream>

void App::OnReady() { std::cout << "app becomes ready\n"; }

void App::OnQuit() { std::cout << "app quits\n"; }
