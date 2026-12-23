#pragma once

typedef double vec1_t;
struct vec2_t { vec1_t x, y; };
struct vec3_t { vec1_t x, y, z; };

class CelestialBody
{
public:
	CelestialBody(vec3_t position, vec1_t radius, vec1_t gradius, vec1_t gravity);

	~CelestialBody();

	vec3_t GetPosition();
	vec3_t GetVelocity();
	vec1_t GetRadius();
	vec1_t GetGradius();
	vec1_t GetGravity();

	void ApplyForce(vec3_t force);

	void Update(float delta);

	void Pull(float delta, CelestialBody &other);

private:
	vec3_t position;
	vec3_t velocity;

	vec1_t radius;
	vec1_t gradius;
	vec1_t gravity;
};
