#ifndef INCLUDE_PONG_H
#define INCLUDE_PONG_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>

void processInput(GLFWwindow* window);
void frameBufferSizeCallback(GLFWwindow* window, int width, int height);

#endif
