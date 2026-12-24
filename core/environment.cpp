#include "environment.h"

#include <stdexcept>

namespace graph3d {

GraphEnvironment &GraphEnvironment::instance() {
	static GraphEnvironment env;
	return env;
}

void GraphEnvironment::reset() {
	bounds_x_ = bounds_y_ = bounds_z_ = {-1.0, 1.0};
	center_ = {0.0, 0.0, 0.0};
	blocks_x_ = blocks_y_ = 1;
	status_.clear();
}

static void check_range(const Range &r) {
	if (!(r.HIGH > r.LOW)) {
		throw std::invalid_argument("bounds must satisfy HIGH > LOW");
	}
}

void GraphEnvironment::set_bounds(const Range &x, const Range &y, const Range &z) {
	check_range(x);
	check_range(y);
	check_range(z);
	bounds_x_ = x;
	bounds_y_ = y;
	bounds_z_ = z;
	center_ = {(x.LOW + x.HIGH) / 2, (y.LOW + y.HIGH) / 2, (z.LOW + z.HIGH) / 2};
}

void GraphEnvironment::set_center(const Point3 &center) { center_ = center; }

void GraphEnvironment::set_block_counts(int across_x, int across_y) {
	if (across_x < 1 || across_y < 1) {
		throw std::invalid_argument("block counts must be >= 1");
	}
	blocks_x_ = across_x;
	blocks_y_ = across_y;
}

void GraphEnvironment::set_status(const std::string &key, const std::string &text) {
	for (auto &entry : status_) {
		if (entry.first == key) {
			entry.second = text;
			return;
		}
	}
	status_.emplace_back(key, text);
}

void GraphEnvironment::clear_status(const std::string &key) {
	for (auto it = status_.begin(); it != status_.end(); ++it) {
		if (it->first == key) {
			status_.erase(it);
			return;
		}
	}
}

std::vector<std::string> GraphEnvironment::status_lines() const {
	std::vector<std::string> lines;
	for (const auto &entry : status_) {
		lines.push_back(entry.second);
	}
	return lines;
}

}  // namespace graph3d
