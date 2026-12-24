#include "../grid.h"
#include "check.h"

using namespace graph3d;

void test_grid() {
	GridSpec s{{0, 1}, {0, 2}, 3, 5};
	CHECK_NEAR(s.step_x(), 0.5, 1e-12);
	CHECK_NEAR(s.step_y(), 0.5, 1e-12);

	// f(x, y) = x + 10 y, values worked out by hand
	auto v = sample_grid([](double x, double y) { return x + 10 * y; }, s);
	CHECK(v.size() == 15);
	CHECK_NEAR(v[0], 0.0, 1e-12);                  // (0, 0)
	CHECK_NEAR(v[2], 1.0, 1e-12);                  // (1, 0): last column hits HIGH exactly
	CHECK_NEAR(v[1 * 3 + 1], 0.5 + 5.0, 1e-12);    // (0.5, 0.5)
	CHECK_NEAR(v[4 * 3 + 2], 1.0 + 20.0, 1e-12);   // (1, 2): last cell

	// minimum legal grid: 2 x 2 points are exactly the corners
	GridSpec c{{-1, 1}, {-1, 1}, 2, 2};
	auto w = sample_grid([](double x, double y) { return x * y; }, c);
	CHECK(w.size() == 4);
	CHECK_NEAR(w[0], 1.0, 1e-12);
	CHECK_NEAR(w[1], -1.0, 1e-12);
	CHECK_NEAR(w[2], -1.0, 1e-12);
	CHECK_NEAR(w[3], 1.0, 1e-12);

	// step shrinks as the resolution grows, and end points never drift
	GridSpec fine{{0, 1}, {0, 1}, 1001, 2};
	CHECK_NEAR(fine.step_x(), 0.001, 1e-12);
	CHECK(fine.x_at(1000) == 1.0);

	// invalid input is rejected, not silently sampled
	CHECK_THROWS(sample_grid([](double, double) { return 0.0; }, GridSpec{{0, 1}, {0, 1}, 1, 5}));
	CHECK_THROWS(sample_grid([](double, double) { return 0.0; }, GridSpec{{1, 1}, {0, 1}, 5, 5}));
	CHECK_THROWS(sample_grid([](double, double) { return 0.0; }, GridSpec{{2, 1}, {0, 1}, 5, 5}));
	CHECK_THROWS(sample_grid([](double, double) { return 0.0; }, GridSpec{{0, NAN}, {0, 1}, 5, 5}));
}
