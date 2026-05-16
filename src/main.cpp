#include <Windows.h>

#include <iostream>
#include <stdexcept>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam,
                            LPARAM lparam) {
  switch (message) {
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
  }

  return DefWindowProc(hwnd, message, wparam, lparam);
}

void runApp() {
  HINSTANCE instance = GetModuleHandle(nullptr);  // 이 실행파일의 인스턴스 핸들

  const char CLASS_NAME[] = "LearnWinClass";  // Windows에 등록할 창 클래스 이름

  WNDCLASS window_class = {};               // Windows에 알려줄 창 설계도 구조체
  window_class.lpfnWndProc = WindowProc;    // 이벤트 처리할 함수 지정
  window_class.hInstance = instance;        // 어느 프로그램에 속하는지 지정
  window_class.lpszClassName = CLASS_NAME;  // 창 클래스를 식별 지정

  RegisterClass(&window_class);  // 창 설계도를 Windows에 등록

  HWND hwnd = CreateWindowEx(0,  // 추가 창 스타일, 특별한 옵션 없이 0 사용
                             CLASS_NAME,  // 어떤 창 설계도를 사용할지 지정
                             "Learn Electron",  // 창 제목 표시줄에 보일 텍스트
                             WS_OVERLAPPEDWINDOW,  // 일반 데스크톱 창 스타일
                             CW_USEDEFAULT,        // 창의 x 위치 Windows 기본값
                             CW_USEDEFAULT,        // 창의 y 위치 Windows 기본값
                             800,                  // 창 너비
                             600,                  // 창 높이
                             nullptr,   // 부모 창 없음(최상위 창이라는 뜻)
                             nullptr,   // 메뉴 안붙임
                             instance,  // 이 창을 만든 프로그램 인스턴스
                             nullptr);  // 창 생성 시 추가로 넘길 사용자 데이터

  if (hwnd == nullptr) {
    throw std::runtime_error("CreateWindowEx failed");
  }

  ShowWindow(hwnd, SW_SHOW);  // 만들어진 창을 화면에 출력

  MSG message = {};  // Windows가 보내는 이벤트 메시지를 담을 구조체

  // 메시지 하나씩 꺼냄. 종료 메시지오면 루프 탈출
  while (GetMessage(&message, nullptr, 0, 0)) {
    TranslateMessage(&message);  // 필요하면 키보드 메시지를 문자 메시지로 보완
    DispatchMessage(&message);   // 메시지를 해당 창의 WindowProc 함수로 보냄
  }
}

int main() {
  try {
    runApp();

    return 0;
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';

    return 1;
  }
}
