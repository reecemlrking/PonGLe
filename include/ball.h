#ifndef INCLUDE_BALL_H
#define INCLUDE_BALL_H
#include "pong.h"
#include "shader.h"
#include "common.h"
#include <glm/ext/vector_float3.hpp>
#include <glm/vec3.hpp>
#include <cmath>

const int NUMBER_OF_VERTICIES = 40;


class Ball {
	public:
		vec3f pos;
		float radius;
		vec3f vel;
		Shader shader;
		float verticies[(NUMBER_OF_VERTICIES)*3];
		int indicies[(NUMBER_OF_VERTICIES - 2)*3];	
		unsigned int VBO, VAO, EBO;

		Ball(vec3f position, float radius, vec3f velocity,const char* vertexPath,const char* fragmentPath) : shader(vertexPath, fragmentPath) {
			pos.x = position.x + 0.1;
			pos.y = position.y;
			pos.z = position.z;
			this->radius = radius;
			vel.x = velocity.x;
			vel.y = velocity.y;
			vel.z = velocity.z;

			// printf("Radius: %f\n", radius);
			makeCircle();
			// printf("Radius: %f\n", radius);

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
			// printf("Radius :%f\n", radius);
			shader.use();
			// shader.set3f("ourColour", 1.0f, 1.0f, 1.0f);
			glBindVertexArray(VAO);
			glDrawElements(GL_TRIANGLES, (NUMBER_OF_VERTICIES-2)*3, GL_UNSIGNED_INT, 0);
			glBindVertexArray(0);

			// int err = glGetError();
			// std::cout << "GL ERROR: " << err << std::endl;

		}

		void move() {
			// std::cout << "Moving" << std::endl;
			pos.x += vel.x;
			if (pos.x + radius > 1.0f) {
				pos.x = 1.0f - radius;
				vel.x = -vel.x;
			} else if (pos.x - radius < -1.0f) {
				pos.x = -1.0f + radius;
				vel.x = -vel.x;
			}
			pos.y += vel.y;
			if (pos.y + radius > 1.0f) {
				pos.y = 1.0f - radius;
				vel.y = -vel.y;
			} else if (pos.y - radius < -1.0f) {
				pos.y = -1.0f + radius;
				vel.y = -vel.y;
			}
			pos.z += vel.z;
			if (pos.z + radius > 1.0f) {
				pos.z = 1.0f - radius;
				vel.z = -vel.z;
			} else if (pos.z - radius < -1.0f) {
				pos.z = -1.0f + radius;
				vel.z = -vel.z;
			}
			makeCircle();

			glBindBuffer(GL_ARRAY_BUFFER, VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(verticies), verticies, GL_DYNAMIC_DRAW);
		}

	private: 
		void makeCircle() {
			double theta = acos(-1.0f) / NUMBER_OF_VERTICIES;
			// std::cout << "Vertecies: " << pos.x << std::endl;
			for (int i = 0; i < (NUMBER_OF_VERTICIES)*3; i+=3) {
				double angle = theta * i;
				float x = pos.x + radius * cos(angle);
				float y = pos.y + radius * sin(angle);
				float z = pos.z;

				verticies[i] = x;
				verticies[i+1] = y;
				verticies[i+2] = z;
				// printf("\t%f, %f, %f\n", x,y,z);

			}
			
			// printf("Indicies\n");
			for (int i = 0,j = 0; i < (NUMBER_OF_VERTICIES-2)*3; i+=3) {
				indicies[i] = 0;
				indicies[i+1] = j+1;
				indicies[i+2] = j+2;
				// printf("\tj=%d: %d, %d, %d\n",j, indicies[i], indicies[i+1], indicies[i+2]);
				j++;
			}
		}
};

#endif
