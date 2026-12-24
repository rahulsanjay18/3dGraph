#include <cmath>

#include "../vector3.h"
#include "check.h"

using namespace graph3d;

static double dist(const Point3 &a, const Point3 &b) {
	return length({a.X - b.X, a.Y - b.Y, a.Z - b.Z});
}

void test_vectors() {
	Vec3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1};
	Vec3 c = cross(x, y);
	CHECK_NEAR(c.X, 0, 1e-12); CHECK_NEAR(c.Y, 0, 1e-12); CHECK_NEAR(c.Z, 1, 1e-12);
	CHECK_NEAR(cross(y, x).Z, -1, 1e-12);                       // anti-commutative
	CHECK_NEAR(length(cross({2, 3, 4}, {2, 3, 4})), 0, 1e-12);   // parallel -> zero
	CHECK_NEAR(dot(x, y), 0, 1e-12);
	CHECK_NEAR(dot({1, 2, 3}, {4, -5, 6}), 12, 1e-12);           // 4 - 10 + 18
	Vec3 s = add({1, 2, 3}, {-1, 5, 0});
	CHECK_NEAR(s.X, 0, 1e-12); CHECK_NEAR(s.Y, 7, 1e-12); CHECK_NEAR(s.Z, 3, 1e-12);
	CHECK_NEAR(subtract({1, 1, 1}, {1, 1, 1}).Y, 0, 1e-12);
	CHECK_NEAR(length({3, 4, 0}), 5, 1e-12);
	CHECK_NEAR(length(normalized({0, 0, 9})), 1, 1e-12);
	CHECK_THROWS(normalized({0, 0, 0}));
	// cross product is perpendicular to both inputs
	Vec3 a{1.5, -2, 0.5}, b{-3, 1, 4};
	Vec3 n = cross(a, b);
	CHECK_NEAR(dot(n, a), 0, 1e-9); CHECK_NEAR(dot(n, b), 0, 1e-9);
	(void)z;

	Arrow ar = make_arrow({1, 2, 3});
	CHECK_NEAR(ar.START.X, 0, 1e-12); CHECK_NEAR(ar.END.Z, 3, 1e-12);
	Arrow at = make_arrow({1, 2, 3}, {10, 10, 10});
	CHECK_NEAR(at.END.X, 11, 1e-12); CHECK_NEAR(at.START.Y, 10, 1e-12);
	Arrow sc = make_arrow({1, 2, 3}, {0, 0, 0}, false, 0.5);
	CHECK_NEAR(sc.END.Y, 1.0, 1e-12);
	Arrow ab = make_arrow({1, 2, 3}, {0, 0, 0}, true, 0.5);     // scale ignored when absolute
	CHECK_NEAR(ab.END.Y, 2.0, 1e-12);
}

void test_camera_ring() {
	auto r = camera_ring(5);
	CHECK_NEAR(r[0].X, 5, 1e-12); CHECK_NEAR(r[1].Y, 5, 1e-12);
	CHECK_NEAR(r[2].X, -5, 1e-12); CHECK_NEAR(r[3].Y, -5, 1e-12);
	CHECK_THROWS(camera_ring(0));
	CHECK_THROWS(camera_ring(-1));

	// invariants under any rotation: radius, equal spacing, opposite points 2r apart, coplanar through the origin
	for (double ax : {0.0, 0.7, 2.0}) {
		for (double ay : {0.0, -1.1, 3.0}) {
			for (double az : {0.0, 0.3, 5.5}) {
				auto q = camera_ring(3, ax, ay, az);
				for (int i = 0; i < 4; i++) {
					CHECK_NEAR(length({q[i].X, q[i].Y, q[i].Z}), 3, 1e-9);
					CHECK_NEAR(dist(q[i], q[(i + 1) % 4]), 3 * std::sqrt(2.0), 1e-9);
				}
				CHECK_NEAR(dist(q[0], q[2]), 6, 1e-9);
				CHECK_NEAR(dist(q[1], q[3]), 6, 1e-9);
				// coplanar: q0, q1, q2 and q3 all satisfy dot(n, q) = 0 with n = q0 x q1
				Vec3 n = cross({q[0].X, q[0].Y, q[0].Z}, {q[1].X, q[1].Y, q[1].Z});
				CHECK_NEAR(dot(n, {q[3].X, q[3].Y, q[3].Z}), 0, 1e-9);
			}
		}
	}
	// quarter turn about z moves camera 0 onto camera 1's old place
	auto q = camera_ring(2, 0, 0, M_PI / 2);
	CHECK_NEAR(q[0].X, 0, 1e-9); CHECK_NEAR(q[0].Y, 2, 1e-9);
	// turning about x by 90 degrees lifts camera 1 from +y to +z
	auto p = camera_ring(2, M_PI / 2);
	CHECK_NEAR(p[1].Z, 2, 1e-9); CHECK_NEAR(p[1].Y, 0, 1e-9);
}
