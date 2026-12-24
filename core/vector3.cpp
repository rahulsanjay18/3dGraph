#include "vector3.h"

#include <cmath>
#include <stdexcept>

namespace graph3d {

Vec3 add(const Vec3 &a, const Vec3 &b) { return {a.X + b.X, a.Y + b.Y, a.Z + b.Z}; }
Vec3 subtract(const Vec3 &a, const Vec3 &b) { return {a.X - b.X, a.Y - b.Y, a.Z - b.Z}; }
Vec3 scale(const Vec3 &a, double k) { return {a.X * k, a.Y * k, a.Z * k}; }
double dot(const Vec3 &a, const Vec3 &b) { return a.X * b.X + a.Y * b.Y + a.Z * b.Z; }

Vec3 cross(const Vec3 &a, const Vec3 &b) {
	return {a.Y * b.Z - a.Z * b.Y, a.Z * b.X - a.X * b.Z, a.X * b.Y - a.Y * b.X};
}

double length(const Vec3 &a) { return std::sqrt(dot(a, a)); }

Vec3 normalized(const Vec3 &a) {
	double len = length(a);
	if (len == 0.0) {
		throw std::invalid_argument("cannot normalise the zero vector");
	}
	return scale(a, 1.0 / len);
}

Arrow make_arrow(const Vec3 &v, const Point3 &origin, bool absolute_length, double display_scale) {
	double k = absolute_length ? 1.0 : display_scale;
	return {origin, {origin.X + v.X * k, origin.Y + v.Y * k, origin.Z + v.Z * k}};
}

static Point3 rotate_x(const Point3 &p, double a) {
	return {p.X, p.Y * std::cos(a) - p.Z * std::sin(a), p.Y * std::sin(a) + p.Z * std::cos(a)};
}
static Point3 rotate_y(const Point3 &p, double a) {
	return {p.X * std::cos(a) + p.Z * std::sin(a), p.Y, -p.X * std::sin(a) + p.Z * std::cos(a)};
}
static Point3 rotate_z(const Point3 &p, double a) {
	return {p.X * std::cos(a) - p.Y * std::sin(a), p.X * std::sin(a) + p.Y * std::cos(a), p.Z};
}

std::array<Point3, 4> camera_ring(double radius, double angle_x, double angle_y, double angle_z) {
	if (!(radius > 0)) {
		throw std::invalid_argument("radius must be positive");
	}
	const Point3 base[4] = {{radius, 0, 0}, {0, radius, 0}, {-radius, 0, 0}, {0, -radius, 0}};
	std::array<Point3, 4> out;
	for (int i = 0; i < 4; i++) {
		out[i] = rotate_z(rotate_y(rotate_x(base[i], angle_x), angle_y), angle_z);
	}
	return out;
}

}  // namespace graph3d
