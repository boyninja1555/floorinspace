#include "celestial-body.hpp"
#include <cmath>
#include <algorithm>

#define SQ(f) ((f)*(f))

CelestialBody::CelestialBody(vec3_t position, vec1_t radius, vec1_t gradius, vec1_t gravity) : position(position), velocity(vec3_t{0.0, 0.0, 0.0}), radius(radius), gradius(gradius), gravity(gravity) {}
CelestialBody::~CelestialBody() {}

vec3_t CelestialBody::GetPosition() { return position; }
vec3_t CelestialBody::GetVelocity() { return velocity; }
vec1_t CelestialBody::GetRadius() { return radius; }
vec1_t CelestialBody::GetGradius() { return gradius; }
vec1_t CelestialBody::GetGravity() { return gravity; }

void CelestialBody::ApplyForce(vec3_t force)
{
	velocity.x += force.x;
	velocity.y += force.y;
	velocity.z += force.z;
}

void CelestialBody::Update(float delta)
{
	position.x += velocity.x * delta;
	position.y += velocity.y * delta;
	position.z += velocity.z * delta;
}

void CelestialBody::Pull(float delta, CelestialBody &other)
{
	/**
	 * Not me learning sphere collisions for fucking gravity...
	 * LITERALLY STOP. NO I DON'T WANNA READ WHATEVER SHIT THAT IS! I DON'T EVEN KNOW WHAT IT MEANS.
	 * I WILL DO MY BEST TO INTERPRET IT UNTIL GRAVITY WORKS I GUESS!!
	 */
	vec3_t xyz2 = other.GetPosition();
	vec1_t x1 = position.x, x2 = xyz2.x;
	vec1_t y1 = position.y, y2 = xyz2.y;
	vec1_t z1 = position.z, z2 = xyz2.z;
	vec1_t distance = std::sqrt(SQ(x2 - x1) + SQ(y2 - y1) + SQ(z2 - z1)); // distance between self and other
	if (distance == 0.0) return;

	vec1_t progress = std::clamp((gradius - distance) / (gradius - radius), 0.0, 1.0); // 0 to 1 (radius to gradius)
	vec1_t pull = gravity * progress; // normalized distance from gradius to radius used to determine axis-independent pull
	vec1_t pull_x = pull * ((x1 - x2) / distance);
	vec1_t pull_y = pull * ((y1 - y2) / distance);
	vec1_t pull_z = pull * ((z1 - z2) / distance);
	other.ApplyForce(vec3_t{pull_x * delta, pull_y * delta, pull_z * delta});
}
