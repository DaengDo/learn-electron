#ifndef LEARN_ELECTRON_SRC_RUNTIME_H
#define LEARN_ELECTRON_SRC_RUNTIME_H

#include <Windows.h>

#include <memory>
#include <string>

class App;
class NativeWindow;

class Runtime {
 public:
  explicit Runtime(const char* className, const char* mainWindowTitle);

  ~Runtime();

  const char* getWindowClassName();
  HINSTANCE getInstanceHandle();

  void registerWindowClass();

  void createMainWindow();

  void runMessageLoop();

  void run(App& app);

 private:
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam,
                                     LPARAM lparam);

  const char* main_window_title;
  const char* class_name;        // Windows에 등록할 창 클래스 이름
  WNDCLASS window_class = {};    // Windows에 알려줄 창 설계도 구조체
  HINSTANCE instance = nullptr;  // 이 실행파일의 인스턴스 핸들
  MSG message = {};              // Windows가 보내는 이벤트 메시지를 담을 구조체
  std::unique_ptr<NativeWindow> main_window;
};

#endif
