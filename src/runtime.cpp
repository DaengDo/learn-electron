#include "runtime.h"

#include <Windows.h>

#include <string>

// class Runtime {
//  public:
//   Runtime(const char className);

//   ~Runtime();

//   void registerWindowClass();

//   void createMainWindow();

//   void runMessageLoop();

//   void run();

//  private:
//   const char class_name[];
// };

Runtime::Runtime(const char className) { class_name = className; }
