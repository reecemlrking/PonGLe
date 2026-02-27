#ifndef INCLUDE_PADDLE_H
#define INCLUDE_PADDLE_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "common.h"
#include "shader.h"

class Paddle {
	public:
		vec3 top_left;
		float speed, width, height;
		Shader shader;
		float verticies[12];
		const int indicies[6] = {
			0, 1, 2,
			0, 2, 3
		};
		unsigned int VAO, VBO, EBO;

		Paddle(vec3 top_left, float height, float width,  float speed, const char* vertexPath, const char* fragmentPath) : shader(vertexPath, fragmentPath) {
			this->top_left.x = top_left.x;
			this->top_left.y = top_left.y;
			this->top_left.z = top_left.z;
			this->speed = speed;
			this->width = width;
			this->height = height;

			makeRect();


			for (int i = 0; i < 12; i++) {
				printf("%f, ", verticies[i]);
			}
			printf("\n");

			glGenBuffers(1, &VBO);
			glGenBuffers(1, &EBO);
			glGenVertexArrays(1, &VAO);

			glBindVertexArray(VAO);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indicies), indicies, GL_DYNAMIC_DRAW);

			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(verticies), verticies, GL_DYNAMIC_DRAW);

			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *) 0);
			glEnableVertexAttribArray(0);
			
			glBindBuffer(GL_ARRAY_BUFFER, 0);
			glBindVertexArray(0);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		}

		void draw() {
			shader.use();

			// shader.set3f("Colour", 1.0f, 1.0f, 1.0f);

			glBindVertexArray(VAO);
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
			glBindVertexArray(0);

		}

		void move(int direction) {
			top_left.y += speed*direction;
			if (top_left.y > 1.0f) {
				top_left.y = 1.0f;
			} 
			if (top_left.y - height < -1.0f) {
				top_left.y = -1.0f + height;
			}
			makeRect();
		}


	private:
		void makeRect() {
			verticies[0] = top_left.x;
			verticies[1] = top_left.y;
			verticies[2] = top_left.z;
			
			verticies[3] = top_left.x;
			verticies[4] = top_left.y - height;
			verticies[5] = top_left.z;

			verticies[6] = top_left.x + width;
			verticies[7] = top_left.y - height;
			verticies[8] = top_left.z;
			

			verticies[9] = top_left.x + width;
			verticies[10] = top_left.y;
			verticies[11] = top_left.z;
			
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(verticies), verticies, GL_DYNAMIC_DRAW);
		}
};

#endif
