// 3-vectors and arrows (ticket #5) and the four-camera ring used for graph rotation (ticket #20).
#pragma once
#include <array>

#include "environment.h"  // Point3

namespace graph3d {

struct Vec3 {
	double X;
	double Y;
	double Z;
};

Vec3 add(const Vec3 &a, const Vec3 &b);
Vec3 subtract(const Vec3 &a, const Vec3 &b);
Vec3 scale(const Vec3 &a, double k);
double dot(const Vec3 &a, const Vec3 &b);
Vec3 cross(const Vec3 &a, const Vec3 &b);
double length(const Vec3 &a);
// Throws std::invalid_argument for the zero vector.
Vec3 normalized(const Vec3 &a);

// A vector drawn as a shape from START to END.
struct Arrow {
	Point3 START;
	Point3 END;
};

// The vector starts at `origin` (default: the origin). `absolute_length` true: it is drawn with its real
// length. False: its length is multiplied by `display_scale` so it follows the graph's zoom.
// (Interpretation of the ticket's "boolean for absolute length"; see docs/STATUS.md.)
Arrow make_arrow(const Vec3 &v, const Point3 &origin = {0, 0, 0}, bool absolute_length = true,
                 double display_scale = 1.0);

// Four camera positions equally spaced (90 degrees apart) on a circle of `radius` around the graph centre
// (the origin). At zero angles they are (r,0,0), (0,r,0), (-r,0,0), (0,-r,0). The ring is then rotated about
// the x axis, then y, then z (radians), which makes the graph look as if it rotates about several axes.
// Throws std::invalid_argument if radius <= 0.
std::array<Point3, 4> camera_ring(double radius, double angle_x = 0, double angle_y = 0, double angle_z = 0);

}  // namespace graph3d
