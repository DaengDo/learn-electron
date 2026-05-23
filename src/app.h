#ifndef APP_H
#define APP_H

class App {
 public:
  App() = default;

  ~App() = default;

  void onReady();

  void onQuit();
};

#endif