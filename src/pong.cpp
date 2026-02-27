#include "../include/pong.h"
#include "../include/ball.h"
#include "../include/paddle.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main(int argc, char** argv) {

	// initialize glfw
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Pong", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	vec3f p = {0.0f, 0.0f, 0.0f};
	vec3f v = {0.01f, 0.005f, 0.0f};
	vec3f p2 = {-0.8f, 0.8f, 0.0f};
	vec3f p3 = {0.7f, -0.4f, 0.0f};
	
	Ball ball(p, 0.01f, v, "src/shaders/ball_shader.vert", "src/shaders/ball_shader.frag");
	Paddle lPaddle(p2, 0.4f, 0.1f, 0.1f, "src/shaders/paddle_shader.vert", "src/shaders/paddle_shader.frag");
	Paddle rPaddle(p3, 0.4f, 0.1f, 0.1f, "src/shaders/paddle_shader.vert", "src/shaders/paddle_shader.frag");

	while (!glfwWindowShouldClose(window)) {
		processInput(window);

		glClearColor(0.2f, 0.0f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		ball.draw();
		lPaddle.draw();
		rPaddle.draw();

		ball.move();
		ball.checkPaddleCollision(lPaddle);
		ball.checkPaddleCollision(rPaddle);
		// handleCollisions(ball, lPaddle, rPaddle);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

}

void processInput(GLFWwindow *window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}

}

void frameBufferSizeCallback(GLFWwindow * window, int width, int height) {
	glViewport(0, 0, width, height);
}

void handleCollisions(Ball b, Paddle pl, Paddle pr) {
	if (b.checkPaddleCollision(pl) || b.checkPaddleCollision(pr)) {
		printf("Bro Collided\n");
		// b.bounce('x');
	}
}
