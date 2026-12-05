#ifndef PHYSICS_H
#define PHYSICS_H

#include<cmath>
#include<algorithm>
#include<vector>
#include "body.h"

constexpr float GRAVITY = -9.8f;

struct Contact {
	glm::vec3 normal{ 0.0f,1.0f,0.0f };
	float depth = 0.0f;
};

inline bool BoxVsBox(const Body& a, const Body& b, Contact& c) {
	glm::vec3 d = b.center() - a.center();
	glm::vec3 overlap = (a.halfExtents() + b.halfExtents()) - glm::abs(d);
	if (overlap.x <= 0.0f || overlap.y <= 0.0f || overlap.z <= 0.0f) return false;

	int axis = 0;
	if (overlap.y < overlap[axis]) axis = 1;
	if (overlap.z < overlap[axis]) axis = 2;

	c.normal = glm::vec3(0.0f);
	c.normal[axis] = d[axis] < 0.0f ? -1.0f : 1.0f;
	c.depth = overlap[axis];
	return true;
}

inline bool SphereVsSpehere(const Body& a, const Body& b, Contact& c) {
	glm::vec3 d = b.center() - a.center();
	float dist = glm::length(d);
	float r = a.radius() + b.radius();
	if (dist >= r) return false;

	c.normal = dist > 1e-6f ? d / dist : glm::vec3(0.0f, 1.0f, 0.0f);
	c.depth = r - dist;
	return true;
}

inline bool SphereVsBox(const Body& s, const Body& x, Contact& c) {
	glm::vec3 sc = s.center();
	glm::vec3 bc = x.center();
	glm::vec3 he = x.halfExtents();
	float r = s.radius();

	glm::vec3 closest = glm::clamp(sc, bc - he, bc + he);
	glm::vec3 diff = sc - closest;
	float dist2 = glm::dot(diff, diff);
	if (dist2 > r * r) return false;
	if (dist2 > 1e-12f) {
		float dist = std::sqrt(dist2);
		c.normal = -diff / dist;
		c.depth = r - dist;
	}
	else {
		glm::vec3 rel = sc - bc;
		int axis = 0;
		float best = 1e9f;
		for (int i = 0; i < 3; ++i) {
			float pen = he[i] - std::fabs(rel[i]);
			if (pen < best) {
				best = pen;
				axis = i;
			}
		}
		c.normal = glm::vec3(0.0f);
		c.normal[axis] = rel[axis] < 0.0f ? 1.0f : -1.0f;
		c.depth = best + r;
	}
	return true;
}

inline bool detect(const Body& a, const Body& b, Contact& c) {
	using T = ColliderType;
	if (a.collider == T::Box && b.collider == T::Box) return BoxVsBox(a, b, c);
	if (a.collider == T::Sphere && b.collider == T::Sphere) return SphereVsSpehere(a, b, c);
	if (a.collider == T::Sphere && b.collider == T::Box) return SphereVsBox(a, b, c);

	if (!SphereVsBox(b, a, c)) return false;
	c.normal = -c.normal;
	return true;
}

inline void resolveCollision(Body& a, Body& b) {
	if (a.isStatic && b.isStatic) return;

	Contact c;
	if (!detect(a, b, c)) return;
	float ia = a.isStatic ? 0.0f : 1.0f;
	float ib = b.isStatic ? 0.0f : 1.0f;
	float total = ia + ib;

	a.position -= c.normal * c.depth * (ia / total);
	b.position += c.normal * c.depth * (ib / total);

	glm::vec3 vRelVec = b.velocity - a.velocity;
	float vRel = glm::dot(vRelVec, c.normal);
	if (vRel >= 0.0f) return;

	float e = std::min(a.restitution, b.restitution);
	if (std::fabs(vRel) < 0.5f) e = 0.0f;
	float j = -(1.0f + e) * vRel / total;
	a.velocity -= c.normal * j * ia;
	b.velocity += c.normal * j * ib;

	glm::vec3 vt = vRelVec - c.normal * vRel;
	float vtLen = glm::length(vt);
	if (vtLen > 1e-6f) {
		glm::vec3 t = vt / vtLen;
		float mu = std::sqrt(a.friction * b.friction);

		float jt = -vtLen / total;
		jt = std::max(jt, -mu * j);

		a.velocity -= t * jt * ia;
		b.velocity += t * jt * ib;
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

