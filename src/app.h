#ifndef LEARN_ELECTRON_SRC_APP_H
#define LEARN_ELECTRON_SRC_APP_H

class App {
 public:
  App() = default;

  ~App() = default;

  void onReady();

  void onQuit();
};

#endif