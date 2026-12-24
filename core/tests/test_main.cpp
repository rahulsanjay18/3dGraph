#include "check.h"
#include <cstdio>

int g_failures = 0;
int g_checks = 0;

void test_grid();
void test_blocks();
void test_environment();
void test_vectors();
void test_camera_ring();
void test_calculus();
void test_grids_3d();
void test_slider();

int main() {
	test_grid();
	test_blocks();
	test_environment();
	test_vectors();
	test_camera_ring();
	test_calculus();
	test_grids_3d();
	test_slider();
	std::printf("%d checks, %d failed\n", g_checks, g_failures);
	return g_failures ? 1 : 0;
}
