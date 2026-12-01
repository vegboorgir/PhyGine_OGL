#ifndef MESH_H
#define MESH_H

#include<glad/glad.h>
#include<glm/glm.hpp>
#include<vector>
#include<memory>
#include<iostream>

struct Bounds {
	glm::vec3 min{ 0.0f };
	glm::vec3 max{ 0.0f };
};

class Mesh
{
public:
	Bounds bounds;

	explicit Mesh(const std::vector<float>& position) {
		if (position.size() < 3) {
			std::cout << "MESH: No Vertex Data" << std::endl;
			return;
		}
		vertexCount = static_cast<int>(position.size() / 3);
		bounds.min = glm::vec3(position[0], position[1], position[2]);
		bounds.max = bounds.min;

		for (size_t i = 0; i + 2 < position.size(); i += 3) {
			glm::vec3 p(position[i], position[i + 1], position[i + 2]);
			bounds.min = glm::min(bounds.min, p);
			bounds.min = glm::max(bounds.max, p);
		}
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);

		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, position.size() * sizeof(float), position.data(), GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	    glEnableVertexAttribArray(0);

	}
	~Mesh() {
		glDeleteVertexArrays(1, &VAO);
		glDeleteBuffers(1, &VBO);
	}
	Mesh(const Mesh&) = delete;
	Mesh& operator = (const Mesh&) = delete;

	void draw() const {
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, vertexCount);
	}

private:
	unsigned int VAO = 0, VBO = 0;
	int vertexCount = 0;
};

inline std::shared_ptr<Mesh> createCube()
{
	std::vector<float> v = {
		// -z face
		-0.5f, -0.5f, -0.5f,   0.5f,  0.5f, -0.5f,   0.5f, -0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,  -0.5f, -0.5f, -0.5f,  -0.5f,  0.5f, -0.5f,

		 // +z face
		 -0.5f, -0.5f,  0.5f,   0.5f, -0.5f,  0.5f,   0.5f,  0.5f,  0.5f,
		  0.5f,  0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,  -0.5f, -0.5f,  0.5f,

		  // -x face
		  -0.5f,  0.5f,  0.5f,  -0.5f,  0.5f, -0.5f,  -0.5f, -0.5f, -0.5f,
		  -0.5f, -0.5f, -0.5f,  -0.5f, -0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,

		  // +x face
		   0.5f,  0.5f,  0.5f,   0.5f, -0.5f, -0.5f,   0.5f,  0.5f, -0.5f,
		   0.5f, -0.5f, -0.5f,   0.5f,  0.5f,  0.5f,   0.5f, -0.5f,  0.5f,

		   // -y face
		   -0.5f, -0.5f, -0.5f,   0.5f, -0.5f, -0.5f,   0.5f, -0.5f,  0.5f,
			0.5f, -0.5f,  0.5f,  -0.5f, -0.5f,  0.5f,  -0.5f, -0.5f, -0.5f,

			// +y face
			-0.5f,  0.5f, -0.5f,   0.5f,  0.5f,  0.5f,   0.5f,  0.5f, -0.5f,
			 0.5f,  0.5f,  0.5f,  -0.5f,  0.5f, -0.5f,  -0.5f,  0.5f,  0.5f
	};
	return std::make_shared<Mesh>(v);
}
#endif // !MESH_H
