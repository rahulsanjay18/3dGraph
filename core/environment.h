// Description of the graph currently on display (ticket #23): a singleton.
// Holds the bounds, the real-coordinate centre, the number of blocks on screen and
// free status text lines (e.g. the equation of a tangent plane).
#pragma once
#include <string>
#include <vector>

#include "grid.h"

namespace graph3d {

struct Point3 {
	double X;
	double Y;
	double Z;
};

class GraphEnvironment {
public:
	static GraphEnvironment &instance();

	// Sets the bounds and moves the centre to the middle of the new bounds.
	// Throws std::invalid_argument if any range is empty or reversed.
	void set_bounds(const Range &x, const Range &y, const Range &z);
	// Overrides the centre (the "real" coordinates shown at the middle of the display).
	void set_center(const Point3 &center);
	void set_block_counts(int across_x, int across_y);  // both must be >= 1

	const Range &bounds_x() const { return bounds_x_; }
	const Range &bounds_y() const { return bounds_y_; }
	const Range &bounds_z() const { return bounds_z_; }
	const Point3 &center() const { return center_; }
	int blocks_on_screen() const { return blocks_x_ * blocks_y_; }

	// Status text shown with the graph. Lines keep insertion order; setting an existing key replaces it.
	void set_status(const std::string &key, const std::string &text);
	void clear_status(const std::string &key);
	std::vector<std::string> status_lines() const;

	// Back to the defaults (bounds [-1, 1], centre 0, 1 block). Mainly for tests.
	void reset();

private:
	GraphEnvironment() { reset(); }
	GraphEnvironment(const GraphEnvironment &) = delete;
	GraphEnvironment &operator=(const GraphEnvironment &) = delete;

	Range bounds_x_, bounds_y_, bounds_z_;
	Point3 center_;
	int blocks_x_, blocks_y_;
	std::vector<std::pair<std::string, std::string>> status_;
};

}  // namespace graph3d
