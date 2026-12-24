// Numerical calculus on graphs: partial derivatives and tangent plane (#9), surface area (#8),
// volume integral (#11), three-variable grids (#10) and a time slider for 4-D graphs (#12).
// All numerical (central differences / midpoint rule): results are approximations, tests state tolerances.
#pragma once
#include <functional>
#include <string>
#include <vector>

#include "grid.h"

namespace graph3d {

using Function3D = std::function<double(double, double, double)>;
using Function4D = std::function<double(double, double, double, double)>;

enum class Axis { X, Y };

// ---- #9 ----
// Central-difference partial derivative of f(x, y) at (x, y). h must be > 0.
double partial(const Function2D &f, Axis with_respect_to, double x, double y, double h = 1e-5);
// The graph of a partial derivative sampled on a grid (same layout as sample_grid).
std::vector<double> partial_grid(const Function2D &f, Axis with_respect_to, const GridSpec &spec);

struct TangentPlane {
	double X0, Y0, Z0;   // the touching point
	double FX, FY;       // slopes
	double z_at(double x, double y) const { return Z0 + FX * (x - X0) + FY * (y - Y0); }
	// Human readable equation for the status text, e.g. "z = 1 + 2 (x - 0) + 3 (y - 0)".
	std::string equation() const;
};
TangentPlane tangent_plane(const Function2D &f, double x0, double y0, double h = 1e-5);

// ---- #8 ----
// Area of the surface z = f(x, y) over the given rectangle (default use: the display range).
// Midpoint rule over RES_X-1 by RES_Y-1 cells of `spec` (spec RES counts points, as everywhere).
double surface_area(const Function2D &f, const GridSpec &spec);

// ---- #10 / #11 ----
struct Grid3Spec {
	Range X, Y, Z;
	int RES_X, RES_Y, RES_Z;   // points per axis, each >= 2
	void validate() const;
	double step_x() const;
	double step_y() const;
	double step_z() const;
};
// RES_X * RES_Y * RES_Z values, index (iz * RES_Y + iy) * RES_X + ix.
std::vector<double> sample_grid3(const Function3D &f, const Grid3Spec &spec);
// Volume integral over the box by the midpoint rule on RES-1 cells per axis.
double triple_integral(const Function3D &f, const Grid3Spec &spec);

// ---- #12 ----
// A slider over a range with a fixed number of positions (>= 2), for graphs with a 4th variable.
struct Slider {
	Range R;
	int STEPS;
	double value_at(int index) const;                  // index is clamped into [0, STEPS-1]
	// Playback: the slider value `elapsed` seconds after pressing play, taking `seconds_per_pass` for one
	// sweep of the whole range. loop=true wraps around; false stops at the end.
	double playback(double elapsed, double seconds_per_pass, bool loop = true) const;
};
// The 3-D "shadow" of a 4-D function at slider value t.
std::vector<double> sample_grid3_at(const Function4D &f, const Grid3Spec &spec, double t);

}  // namespace graph3d
