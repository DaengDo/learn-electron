#ifndef LEARN_ELECTRON_SRC_RUNTIME_H_
#define LEARN_ELECTRON_SRC_RUNTIME_H_

#include <windows.h>

#include <memory>

class App;
class NativeWindow;

class Runtime {
 public:
  explicit Runtime(const char* class_name, const char* main_window_title);

  ~Runtime();

  const char* window_class_name() const;
  HINSTANCE instance_handle() const;

  void RegisterWindowClass();

  void CreateMainWindow();

  void RunMessageLoop();

  void Run(App& app);

 private:
  static LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT message,
                                          WPARAM wparam, LPARAM lparam);

  const char* class_name_;         // Windows에 등록할 창 클래스 이름
  const char* main_window_title_;  // 창 작업 표시줄에 출력될 문자열
  WNDCLASS window_class_ = {};     // Windows에 알려줄 창 설계도 구조체
  HINSTANCE instance_ = nullptr;   // 이 실행파일의 인스턴스 핸들
  MSG message_ = {};  // Windows가 보내는 이벤트 메시지를 담을 구조체
  std::unique_ptr<NativeWindow> main_window_;
};

#endif
