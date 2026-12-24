#include <cmath>

#include "../blocks.h"
#include "../environment.h"
#include "check.h"

using namespace graph3d;

void test_blocks() {
	Range z{-1, 1};
	CHECK_NEAR(block_height(-1, z, 10), 0.0, 1e-12);
	CHECK_NEAR(block_height(0, z, 10), 5.0, 1e-12);
	CHECK_NEAR(block_height(1, z, 10), 10.0, 1e-12);
	CHECK_NEAR(block_height(5, z, 10), 10.0, 1e-12);    // clamped high
	CHECK_NEAR(block_height(-5, z, 10), 0.0, 1e-12);    // clamped low
	CHECK_NEAR(block_height(NAN, z, 10), 0.0, 1e-12);
	CHECK_NEAR(block_height(INFINITY, z, 10), 0.0, 1e-12);
	CHECK_THROWS(block_height(0, Range{1, 1}, 10));
	CHECK_THROWS(block_height(0, z, 0));

	// monotone: a larger z never gives a smaller block
	double last = -1;
	for (int i = 0; i <= 100; i++) {
		double h = block_height(-1.5 + i * 0.03, z, 7);
		CHECK(h >= last);
		last = h;
	}

	GridSpec s{{0, 1}, {0, 1}, 2, 2};
	auto values = sample_grid([](double x, double y) { return x - y; }, s);  // 0, 1, -1, 0
	auto b = map_blocks(values, s, z, 2.0);
	CHECK(b.size() == 4);
	CHECK(b[1].IX == 1 && b[1].IY == 0);
	CHECK_NEAR(b[1].X, 1.0, 1e-12);
	CHECK_NEAR(b[1].HEIGHT, 2.0, 1e-12);   // z = 1 -> full height
	CHECK_NEAR(b[2].HEIGHT, 0.0, 1e-12);   // z = -1 -> flat
	CHECK_NEAR(b[0].HEIGHT, 1.0, 1e-12);   // z = 0 -> half
	CHECK_THROWS(map_blocks({1.0, 2.0, 3.0}, s, z, 2.0));
}

void test_environment() {
	auto &env = GraphEnvironment::instance();
	env.reset();
	CHECK(&env == &GraphEnvironment::instance());       // really a singleton
	CHECK(env.blocks_on_screen() == 1);

	env.set_bounds({0, 4}, {-2, 2}, {10, 20});
	CHECK_NEAR(env.center().X, 2.0, 1e-12);
	CHECK_NEAR(env.center().Y, 0.0, 1e-12);
	CHECK_NEAR(env.center().Z, 15.0, 1e-12);
	env.set_center({1, 1, 1});
	CHECK_NEAR(env.center().X, 1.0, 1e-12);

	env.set_block_counts(8, 4);
	CHECK(env.blocks_on_screen() == 32);
	CHECK_THROWS(env.set_block_counts(0, 4));
	CHECK_THROWS(env.set_bounds({1, 1}, {0, 1}, {0, 1}));
	CHECK_NEAR(env.bounds_x().HIGH, 4.0, 1e-12);        // failed call left old bounds alone

	env.set_status("plane", "z = 2x");
	env.set_status("other", "hello");
	env.set_status("plane", "z = 3x");                  // replaces, keeps position
	auto lines = env.status_lines();
	CHECK(lines.size() == 2 && lines[0] == "z = 3x" && lines[1] == "hello");
	env.clear_status("plane");
	env.clear_status("missing");                        // no-op
	CHECK(env.status_lines().size() == 1);
	env.reset();
	CHECK(env.status_lines().empty() && env.blocks_on_screen() == 1);
}
