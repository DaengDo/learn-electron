#include "runtime.h"

#include <windows.h>

#include <iostream>
#include <stdexcept>

#include "app.h"
#include "native_window.h"
#include "renderer.h"

Runtime::Runtime(const char* class_name, const char* main_window_title)
    : class_name_(class_name),
      main_window_title_(main_window_title),
      instance_(GetModuleHandle(nullptr)),
      main_window_(nullptr) {}

Runtime::~Runtime() = default;

LRESULT CALLBACK Runtime::WindowProcedure(HWND hwnd, UINT message,
                                          WPARAM wparam, LPARAM lparam) {
  switch (message) {
    case WM_PAINT: {
      PAINTSTRUCT paint;
      HDC device_context = BeginPaint(hwnd, &paint);

      Renderer renderer{};

      renderer.Paint(device_context);

      EndPaint(hwnd, &paint);

      return 0;
    }

    case WM_DESTROY: {
      PostQuitMessage(0);
      return 0;
    }
  }

  return DefWindowProc(hwnd, message, wparam, lparam);
}

const char* Runtime::window_class_name() const { return class_name_; }
HINSTANCE Runtime::instance_handle() const { return instance_; }

void Runtime::RegisterWindowClass() {
  window_class_.lpfnWndProc =
      Runtime::WindowProcedure;               // 이벤트 처리할 함수 지정
  window_class_.hInstance = instance_;        // 어느 프로그램에 속하는지 지정
  window_class_.lpszClassName = class_name_;  // 창 클래스를 식별 지정

  if (RegisterClass(&window_class_) == 0) {
    throw std::runtime_error("RegisterClass failed");
  }
}

void Runtime::CreateMainWindow() {
  main_window_ = std::make_unique<NativeWindow>(*this, main_window_title_);
  main_window_->Show();
}

void Runtime::RunMessageLoop() {
  std::cout << "message loop runs\n";

  while (GetMessage(&message_, nullptr, 0, 0)) {
    TranslateMessage(&message_);  // 필요하면 키보드 메시지를 문자 메시지로 보완
    DispatchMessage(&message_);   // 메시지를 해당 창의 WindowProcedure로 보냄
  }
}

void Runtime::Run(App& app) {
  std::cout << "native runtime starts\n";

  app.OnReady();

  RegisterWindowClass();

  CreateMainWindow();

  RunMessageLoop();

  app.OnQuit();
}
