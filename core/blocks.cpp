#include "blocks.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace graph3d {

double block_height(double z, const Range &z_range, double max_height) {
	if (!(z_range.HIGH > z_range.LOW) || !(max_height > 0)) {
		throw std::invalid_argument("block_height: need HIGH > LOW and max_height > 0");
	}
	if (!std::isfinite(z)) {
		return 0.0;
	}
	double t = (z - z_range.LOW) / (z_range.HIGH - z_range.LOW);
	return std::min(1.0, std::max(0.0, t)) * max_height;
}

std::vector<Block> map_blocks(const std::vector<double> &values, const GridSpec &spec,
                              const Range &z_range, double max_height) {
	spec.validate();
	if (values.size() != static_cast<size_t>(spec.RES_X) * spec.RES_Y) {
		throw std::invalid_argument("map_blocks: values do not match the grid size");
	}
	std::vector<Block> blocks;
	blocks.reserve(values.size());
	for (int iy = 0; iy < spec.RES_Y; iy++) {
		for (int ix = 0; ix < spec.RES_X; ix++) {
			double z = values[static_cast<size_t>(iy) * spec.RES_X + ix];
			blocks.push_back({ix, iy, spec.x_at(ix), spec.y_at(iy), z, block_height(z, z_range, max_height)});
		}
	}
	return blocks;
}

}  // namespace graph3d
