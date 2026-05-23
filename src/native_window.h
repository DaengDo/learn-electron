#ifndef LEARN_ELECTRON_SRC_NATIVE_WINDOW_H
#define LEARN_ELECTRON_SRC_NATIVE_WINDOW_H

#include <Windows.h>

#include <string>

class Runtime;

class NativeWindow {
 public:
  explicit NativeWindow(Runtime& runtime, const char* windowTitle);

  ~NativeWindow() = default;

  void showWindow();

 private:
  HWND window_handle = nullptr;  // 창 하나를 가리키는 핸들
};

#endif