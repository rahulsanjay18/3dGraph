#include "check.h"
#include <cstdio>

int g_failures = 0;
int g_checks = 0;

void test_grid();

int main() {
	test_grid();
	std::printf("%d checks, %d failed\n", g_checks, g_failures);
	return g_failures ? 1 : 0;
}
