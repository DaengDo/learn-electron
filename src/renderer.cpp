#include "renderer.h"

#include <windows.h>

void Renderer::Paint(HDC device_context) {
  TextOut(device_context, 40, 40, "Hello from WM_PAINT", 19);
};
