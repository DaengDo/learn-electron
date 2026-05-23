#include "native_window.h"

#include <iostream>
#include <stdexcept>

#include "runtime.h"

NativeWindow::NativeWindow(Runtime& runtime, const char* window_title) {
  window_handle_ = CreateWindowEx(
      0,                            // 추가 창 스타일, 특별한 옵션 없이 0 사용
      runtime.window_class_name(),  // 어떤 창 설계도를 사용할지 지정
      window_title,                 // 창 제목 표시줄에 보일 텍스트
      WS_OVERLAPPEDWINDOW,          // 일반 데스크톱 창 스타일
      CW_USEDEFAULT,                // 창의 x 위치 Windows 기본값
      CW_USEDEFAULT,                // 창의 y 위치 Windows 기본값
      800,                          // 창 너비
      600,                          // 창 높이
      nullptr,                      // 부모 창 없음(최상위 창이라는 뜻)
      nullptr,                      // 메뉴 안붙임
      runtime.instance_handle(),    // 이 창을 만든 프로그램 인스턴스
      nullptr);                     // 창 생성 시 추가로 넘길 사용자 데이터
}

void NativeWindow::Show() {
  if (window_handle_ == nullptr) {
    throw std::runtime_error("window handle is not initialized");
  }

  ShowWindow(window_handle_, SW_SHOW);

  std::cout << "window appears\n";
}
