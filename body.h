#ifndef BODY_H
#define BODY_H

#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<memory>
#include "mesh.h"

struct Body {
	std::shared_ptr<Mesh> mesh;
	glm::vec3 position{ 0.0f };
	glm::vec3 velocity{ 0.0f };
	glm::vec3 scale{ 1.0f };
	glm::vec3 color{ 1.0f };
	bool isStatic = false;
	float restitution = 0.6f;

	glm::vec3 localCenter() const { return (mesh->bounds.min + mesh->bounds.max) * 0.5f * scale; }
	glm::vec3 center()		const { return position + localCenter(); }
	glm::vec3 halfExtents() const { return (mesh->bounds.min - mesh->bounds.max) * 0.5f * scale; }

	glm::mat4 modelMatrix() const {
		glm::mat4 m(1.0f);
		m = glm::translate(m, position);
		m = glm::scale(m, scale);
		return m;
	}
};
#endif // !BODY_H
