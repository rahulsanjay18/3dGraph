// Sampling a function z = f(x, y) over a rectangle (ticket #3).
// This is pure math with no Urho3D dependency, so it can be tested without a graphics stack.
#pragma once
#include <functional>
#include <vector>

namespace graph3d {

using Function2D = std::function<double(double, double)>;

struct Range {
	double LOW;
	double HIGH;
};

// A rectangle plus how many sample points to take along each axis.
// RES_X / RES_Y count POINTS (both end points included), so each must be >= 2.
struct GridSpec {
	Range X;
	Range Y;
	int RES_X;
	int RES_Y;

	// Throws std::invalid_argument if a range is empty/reversed/not finite or a resolution is < 2.
	void validate() const;
	// Distance between neighbouring sample points: (HIGH - LOW) / (RES - 1).
	double step_x() const;
	double step_y() const;
	// Coordinate of sample column ix / row iy (the last index returns HIGH exactly).
	double x_at(int ix) const;
	double y_at(int iy) const;
};

// Returns RES_X * RES_Y values, row-major: value(ix, iy) is at index iy * RES_X + ix.
std::vector<double> sample_grid(const Function2D &f, const GridSpec &spec);

}  // namespace graph3d
