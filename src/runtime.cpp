#include "runtime.h"

#include <Windows.h>

#include <iostream>
#include <stdexcept>
#include <string>

#include "app.h"

Runtime::Runtime(const char* className) {
  class_name = className;
  instance = GetModuleHandle(nullptr);
}

LRESULT CALLBACK Runtime::WindowProc(HWND hwnd, UINT message, WPARAM wparam,
                                     LPARAM lparam) {
  switch (message) {
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
  }

  return DefWindowProc(hwnd, message, wparam, lparam);
}

void Runtime::registerWindowClass() {
  window_class.lpfnWndProc = Runtime::WindowProc;  // 이벤트 처리할 함수 지정
  window_class.hInstance = instance;  // 어느 프로그램에 속하는지 지정
  window_class.lpszClassName = class_name.c_str();  // 창 클래스를 식별 지정

  if (RegisterClass(&window_class) == 0) {
    throw std::runtime_error("RegisterClass failed");
  }
}

void Runtime::createMainWindow() {
  window_handle = CreateWindowEx(
      0,                         // 추가 창 스타일, 특별한 옵션 없이 0 사용
      this->class_name.c_str(),  // 어떤 창 설계도를 사용할지 지정
      "Learn Electron",          // 창 제목 표시줄에 보일 텍스트
      WS_OVERLAPPEDWINDOW,       // 일반 데스크톱 창 스타일
      CW_USEDEFAULT,             // 창의 x 위치 Windows 기본값
      CW_USEDEFAULT,             // 창의 y 위치 Windows 기본값
      800,                       // 창 너비
      600,                       // 창 높이
      nullptr,                   // 부모 창 없음(최상위 창이라는 뜻)
      nullptr,                   // 메뉴 안붙임
      instance,                  // 이 창을 만든 프로그램 인스턴스
      nullptr);                  // 창 생성 시 추가로 넘길 사용자 데이터
}

void Runtime::showWindow() {
  std::cout << "window appears\n";

  ShowWindow(window_handle, SW_SHOW);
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

  if (window_handle == nullptr) {
    throw std::runtime_error("CreateWindowEx failed");
  }

  showWindow();

  runMessageLoop();

  app.onQuit();
}
