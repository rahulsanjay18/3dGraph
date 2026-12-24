#include "check.h"
#include <cstdio>

int g_failures = 0;
int g_checks = 0;

void test_grid();
void test_blocks();
void test_environment();
void test_vectors();
void test_camera_ring();

int main() {
	test_grid();
	test_blocks();
	test_environment();
	test_vectors();
	test_camera_ring();
	std::printf("%d checks, %d failed\n", g_checks, g_failures);
	return g_failures ? 1 : 0;
}
