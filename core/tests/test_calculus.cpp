#include <cmath>

#include "../calculus.h"
#include "check.h"

using namespace graph3d;

void test_calculus() {
	// partial derivatives of x^2 y: fx = 2xy, fy = x^2
	Function2D f = [](double x, double y) { return x * x * y; };
	CHECK_NEAR(partial(f, Axis::X, 3, 2), 12.0, 1e-5);
	CHECK_NEAR(partial(f, Axis::Y, 3, 2), 9.0, 1e-5);
	CHECK_THROWS(partial(f, Axis::X, 1, 1, 0));
	GridSpec g{{0, 2}, {0, 2}, 3, 3};
	auto dfx = partial_grid(f, Axis::X, g);
	CHECK_NEAR(dfx[2 * 3 + 2], 8.0, 1e-5);     // at (2,2): 2*2*2

	// tangent plane to z = x^2 + y^2 at (1, 2): z0 = 5, fx = 2, fy = 4
	auto tp = tangent_plane([](double x, double y) { return x * x + y * y; }, 1, 2);
	CHECK_NEAR(tp.Z0, 5, 1e-12); CHECK_NEAR(tp.FX, 2, 1e-5); CHECK_NEAR(tp.FY, 4, 1e-5);
	CHECK_NEAR(tp.z_at(1, 2), 5, 1e-12);
	CHECK_NEAR(tp.z_at(2, 3), 5 + 2 + 4, 1e-5);
	CHECK(tp.equation().find("z = 5") == 0);

	// surface area: plane z = 2x + 3y over [0,1]^2 is sqrt(1+4+9); z = x^2 over the unit square is sqrt5/2 + asinh(2)/4
	GridSpec u{{0, 1}, {0, 1}, 41, 41};
	CHECK_NEAR(surface_area([](double x, double y) { return 2 * x + 3 * y; }, u), std::sqrt(14.0), 1e-6);
	CHECK_NEAR(surface_area([](double, double) { return 7.0; }, u), 1.0, 1e-9);
	CHECK_NEAR(surface_area([](double x, double) { return x * x; }, u), std::sqrt(5.0) / 2 + std::asinh(2.0) / 4, 1e-3);
	// invariant: area of any surface over a region is at least the flat area
	CHECK(surface_area([](double x, double y) { return std::sin(5 * x) * y; }, u) >= 1.0);
	CHECK_THROWS(surface_area([](double, double) { return 0.0; }, GridSpec{{0, 1}, {0, 1}, 1, 5}));
}

void test_grids_3d() {
	Grid3Spec s{{0, 1}, {0, 2}, {0, 3}, 3, 3, 4};
	auto v = sample_grid3([](double x, double y, double z) { return x + 10 * y + 100 * z; }, s);
	CHECK(v.size() == 36);
	CHECK_NEAR(v[0], 0, 1e-12);
	CHECK_NEAR(v[35], 1 + 20 + 300, 1e-12);                 // last corner
	CHECK_NEAR(v[(1 * 3 + 2) * 3 + 1], 0.5 + 20 + 100, 1e-12);   // ix=1, iy=2, iz=1
	CHECK_THROWS(sample_grid3([](double, double, double) { return 0.0; }, Grid3Spec{{0, 1}, {0, 1}, {1, 1}, 3, 3, 3}));
	CHECK_THROWS(sample_grid3([](double, double, double) { return 0.0; }, Grid3Spec{{0, 1}, {0, 1}, {0, 1}, 3, 1, 3}));

	// integrals: constant = volume; x*y*z over unit cube = 1/8; empty-ish region scales
	Grid3Spec cube{{0, 1}, {0, 1}, {0, 1}, 21, 21, 21};
	CHECK_NEAR(triple_integral([](double, double, double) { return 1.0; }, cube), 1.0, 1e-9);
	CHECK_NEAR(triple_integral([](double x, double y, double z) { return x * y * z; }, cube), 0.125, 1e-4);
	Grid3Spec box{{0, 2}, {0, 3}, {0, 4}, 5, 5, 5};
	CHECK_NEAR(triple_integral([](double, double, double) { return 2.0; }, box), 48.0, 1e-9);
}

void test_slider() {
	Slider sl{{0, 10}, 6};
	CHECK_NEAR(sl.value_at(0), 0, 1e-12);
	CHECK_NEAR(sl.value_at(1), 2, 1e-12);
	CHECK_NEAR(sl.value_at(5), 10, 1e-12);
	CHECK_NEAR(sl.value_at(-3), 0, 1e-12);          // clamped
	CHECK_NEAR(sl.value_at(99), 10, 1e-12);
	CHECK_THROWS((Slider{{0, 10}, 1}).value_at(0));

	CHECK_NEAR(sl.playback(0, 4), 0, 1e-12);
	CHECK_NEAR(sl.playback(1, 4), 2.5, 1e-12);
	CHECK_NEAR(sl.playback(5, 4), 2.5, 1e-12);                 // looped
	CHECK_NEAR(sl.playback(9, 4, false), 10, 1e-12);           // stops at the end
	CHECK_NEAR(sl.playback(-1, 4), 0, 1e-12);
	CHECK_THROWS(sl.playback(1, 0));

	// 4-D: f(x,y,z,t) = x + t; the slice at t=2 is the t=0 slice shifted by 2
	Grid3Spec s{{0, 1}, {0, 1}, {0, 1}, 2, 2, 2};
	auto a = sample_grid3_at([](double x, double, double, double t) { return x + t; }, s, 0);
	auto b = sample_grid3_at([](double x, double, double, double t) { return x + t; }, s, 2);
	CHECK(a.size() == b.size());
	for (size_t i = 0; i < a.size(); i++) {
		CHECK_NEAR(b[i] - a[i], 2.0, 1e-12);
	}
}
