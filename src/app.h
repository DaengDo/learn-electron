#ifndef LEARN_ELECTRON_SRC_APP_H_
#define LEARN_ELECTRON_SRC_APP_H_

class App {
 public:
  App() = default;

  ~App() = default;

  void OnReady();

  void OnQuit();
};

#endif
