#ifndef _RUNTIME_H
#define _RUNTIME_H

#include <string>

class Runtime {
 public:
  Runtime(const char className);

  ~Runtime();

  void registerWindowClass();

  void createMainWindow();

  void runMessageLoop();

  void run();

 private:
  std::string class_name;
};

#endif