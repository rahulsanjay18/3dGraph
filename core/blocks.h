// Mapping sampled z values onto blocks (ticket #6).
#pragma once
#include <vector>

#include "grid.h"

namespace graph3d {

// One block of the displayed graph.
struct Block {
	int IX;          // column in the grid
	int IY;          // row in the grid
	double X;        // real x coordinate
	double Y;        // real y coordinate
	double Z;        // the function value
	double HEIGHT;   // display height in [0, MAX_HEIGHT]
};

// Linear map of z from [z_range.LOW, z_range.HIGH] to [0, max_height].
// Values outside the range are clamped; NaN and infinities give 0 (hidden).
// Throws std::invalid_argument for an empty z range or max_height <= 0.
double block_height(double z, const Range &z_range, double max_height);

// Pairs each grid cell of `values` (row-major, as from sample_grid) with its coordinates and height.
// Throws std::invalid_argument if values.size() != RES_X * RES_Y.
std::vector<Block> map_blocks(const std::vector<double> &values, const GridSpec &spec,
                              const Range &z_range, double max_height);

}  // namespace graph3d
