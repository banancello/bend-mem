#ifndef BEND_IO_GLFW_BRIDGE_H
#define BEND_IO_GLFW_BRIDGE_H
#include <stdint.h>
struct GLFWwindow;
int io_glfw_get_window(uint32_t handle, struct GLFWwindow **out_window);
#endif
