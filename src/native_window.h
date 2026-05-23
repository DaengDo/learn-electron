#ifndef LEARN_ELECTRON_SRC_NATIVE_WINDOW_H_
#define LEARN_ELECTRON_SRC_NATIVE_WINDOW_H_

#include <windows.h>

class Runtime;

class NativeWindow {
 public:
  explicit NativeWindow(Runtime& runtime, const char* window_title);

  ~NativeWindow() = default;

  void Show();

 private:
  HWND window_handle_ = nullptr;  // 창 하나를 가리키는 핸들
};

#endif
