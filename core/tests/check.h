// Minimal test helper: no external dependencies, so the tests build anywhere with a C++17 compiler.
#pragma once
#include <cmath>
#include <cstdio>
#include <stdexcept>

extern int g_failures;
extern int g_checks;

#define CHECK(cond) do { g_checks++; if (!(cond)) { g_failures++; \
	std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

#define CHECK_NEAR(a, b, tol) do { g_checks++; double a_ = (a), b_ = (b); \
	if (!(std::fabs(a_ - b_) <= (tol))) { g_failures++; \
	std::printf("FAIL %s:%d: %s = %g, expected %g (tol %g)\n", __FILE__, __LINE__, #a, a_, b_, (double)(tol)); } } while (0)

#define CHECK_THROWS(expr) do { g_checks++; bool threw_ = false; \
	try { (void)(expr); } catch (const std::exception &) { threw_ = true; } \
	if (!threw_) { g_failures++; std::printf("FAIL %s:%d: %s did not throw\n", __FILE__, __LINE__, #expr); } } while (0)
