#include "runtime.h"

#include <Windows.h>

#include <iostream>
#include <stdexcept>
#include <string>

#include "app.h"
#include "native_window.h"

Runtime::Runtime(const char* className, const char* mainWindowTitle)
    : class_name(className),
      main_window_title(mainWindowTitle),
      instance(GetModuleHandle(nullptr)),
      main_window(nullptr) {};

Runtime::~Runtime() = default;

LRESULT CALLBACK Runtime::WindowProc(HWND hwnd, UINT message, WPARAM wparam,
                                     LPARAM lparam) {
  switch (message) {
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
  }

  return DefWindowProc(hwnd, message, wparam, lparam);
}

const char* Runtime::getWindowClassName() { return this->class_name; }
HINSTANCE Runtime::getInstanceHandle() { return this->instance; };

void Runtime::registerWindowClass() {
  window_class.lpfnWndProc = Runtime::WindowProc;  // 이벤트 처리할 함수 지정
  window_class.hInstance = instance;        // 어느 프로그램에 속하는지 지정
  window_class.lpszClassName = class_name;  // 창 클래스를 식별 지정

  if (RegisterClass(&window_class) == 0) {
    throw std::runtime_error("RegisterClass failed");
  }
}

void Runtime::createMainWindow() {
  main_window = std::make_unique<NativeWindow>(*this, main_window_title);
  main_window->showWindow();
}

void Runtime::runMessageLoop() {
  std::cout << "message loop runs\n";

  while (GetMessage(&message, nullptr, 0, 0)) {
    TranslateMessage(&message);  // 필요하면 키보드 메시지를 문자 메시지로 보완
    DispatchMessage(&message);   // 메시지를 해당 창의 WindowProc 함수로 보냄
  }
}

void Runtime::run(App& app) {
  std::cout << "native runtime starts\n";

  app.onReady();

  registerWindowClass();

  createMainWindow();

  runMessageLoop();

  app.onQuit();
}
