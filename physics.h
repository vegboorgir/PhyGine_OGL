#ifndef PHYSICS_H
#define PHYSICS_H

#include<cmath>
#include<algorithm>
#include<vector>
#include "body.h"

constexpr float GRAVITY = -9.8f;

inline void resolveCollision(Body& a, Body& b) {
	if (a.isStatic && b.isStatic) return;
	glm::vec3 d = b.center() - a.center();
	glm::vec3 overlap = (a.halfExtents() + b.halfExtents()) - glm::abs(d);
	if (overlap.x <= 0.0f || overlap.y <= 0.0f || overlap.z <= 0.0f)return;

	int axis = 0;
	if (overlap.y < overlap[axis]) axis = 1;
	if (overlap.z < overlap[axis]) axis = 2;
	float sign = d[axis] < 0.0f ? -1.0f : 1.0f;

	float ia = a.isStatic ? 0.0f : 1.0f;
	float ib = b.isStatic ? 0.0f : 1.0f;
	float total = ia + ib;

	a.position[axis] -= sign * overlap[axis] * (ia / total);
	b.position[axis] += sign * overlap[axis] * (ib / total);

	float vRel = (b.velocity[axis] - a.velocity[axis]) * sign;
	if (vRel < 0.0f) {
		float e = std::min(a.restitution, b.restitution);
		if (std::fabs(vRel) < 0.5f) e = 0.0f;
		float j = -(1.0f + e) * vRel / total;
		a.velocity[axis] -= sign * j * ia;
		b.velocity[axis] += sign * j * ib;

	}
}

inline void stepWorld(std::vector<Body>& bodies, float dt) {
	for (Body& b : bodies) {
		if (b.isStatic) continue;
		b.velocity.y += GRAVITY * dt;
		b.position += b.velocity * dt;
	}

	for (size_t i = 0; i < bodies.size(); i++)
		for (size_t j = i + 1; j < bodies.size(); j++)
			resolveCollision(bodies[i], bodies[j]);
}
#endif // !PHYSICS_H;

