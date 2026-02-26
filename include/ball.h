#ifndef INCLUDE_BALL_H
#define INCLUDE_BALL_H
#include "pong.h"
#include "shader.h"
#include <cmath>

typedef struct vec3f {
	float x;
	float y;
	float z;
} vec3;

class Ball {
	public:
		vec3f pos;
		float radius;
		vec3f vel;
		Shader shader;
		float verticies[27];
		const unsigned int indicies[27] = {
			0, 1, 2, // first triangle
			0, 2, 3, // second
			0, 3, 4, // third
			0, 4, 5, // etc...
			0, 5, 6,
			0, 6, 7,
			0, 7, 8,
			0, 8, 1
		};
		unsigned int VBO, VAO, EBO;

		Ball(vec3f position, float radius, vec3f velocity,const char* vertexPath,const char* fragmentPath) : shader(vertexPath, fragmentPath) {
			pos.x = position.x;
			pos.y = position.y;
			pos.z = position.z;
			radius = radius;
			vel.x = velocity.x;
			vel.y = velocity.y;
			vel.z = velocity.z;
			float diag = sqrt(radius * radius / 2);
			// vertex 0
			verticies[0] = pos.x;
			verticies[1] = pos.y;
			verticies[2] = pos.z;
			// vertex 1
			verticies[3] = pos.x;
			verticies[4] = pos.y + radius;
			verticies[5] = pos.z;
			// vertex 2
			verticies[6] = pos.x + diag;
			verticies[7] = pos.y + diag;
			verticies[8] = pos.z;
			// vertex 3
			verticies[9] = pos.x + radius;
			verticies[10] = pos.y;
			verticies[11] = pos.z;
			// vertex 4
			verticies[12] = pos.x + diag;
			verticies[13] = pos.y - diag;
			verticies[14] = pos.z;
			// vertex 5
			verticies[15] = pos.x;
			verticies[16] = pos.y - radius;
			verticies[17] = pos.z;
			// vertex 6
			verticies[18] = pos.x - diag;
			verticies[19] = pos.y - diag;
			verticies[20] = pos.z;
			// vertex 7
			verticies[21] = pos.x - radius;
			verticies[22] = pos.y;
			verticies[23] = pos.z;
			// vertex 8
			verticies[24] = pos.x - diag;
			verticies[25] = pos.y + diag;
			verticies[26] = pos.z;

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
					
		}

		void draw() {
			shader.use();
			// shader.set3f("ourColour", 1.0f, 1.0f, 1.0f);
			glBindVertexArray(VAO);
			glDrawElements(GL_TRIANGLES, 27, GL_UNSIGNED_INT, 0);
			glBindVertexArray(0);

			// int err = glGetError();
			// std::cout << "GL ERROR: " << err << std::endl;

		}

		void move() {
			std::cout << "Moving" << std::endl;
			for (int i = 0; i < 27; i = i + 3) {

				verticies[i] += vel.x;
				if (verticies[i] > 1.0f) {
					verticies[i] = 1.0f;
					vel.x = -vel.x;
				}
				if (verticies[i] < -1.0f) {
					verticies[i] = -1.0f;
					vel.x = -vel.x;
				}
				verticies[i+1] += vel.y;
				if (verticies[i+1] > 1.0f) {
					verticies[i+1] = 1.0f;
					vel.x = -vel.y;
				}
				if (verticies[i+1] < -1.0f) {
					verticies[i+1] = -1.0f;
					vel.x = -vel.y;
				}
				verticies[i+2] += vel.z;
				if (verticies[i+2] > 1.0f) {
					verticies[i+2] = 1.0f;
					vel.x = -vel.z;
				}
				if (verticies[i+2] < -1.0f) {
					verticies[i+2] = -1.0f;
					vel.x = -vel.z;
				}
				std::cout << "\t" << verticies[i] << " " << verticies[i+1] << " " << verticies[i+2] << std::endl;
			}
			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(verticies), verticies, GL_DYNAMIC_DRAW);
			
		}
};

#endif
