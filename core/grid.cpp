#include "grid.h"

#include <cmath>
#include <stdexcept>
#include <string>

namespace graph3d {

static void validate_range(const Range &r, int res, const char *axis) {
	if (!std::isfinite(r.LOW) || !std::isfinite(r.HIGH) || !(r.HIGH > r.LOW)) {
		throw std::invalid_argument(std::string("invalid range on axis ") + axis);
	}
	if (res < 2) {
		throw std::invalid_argument(std::string("resolution must be >= 2 on axis ") + axis);
	}
}

void GridSpec::validate() const {
	validate_range(X, RES_X, "x");
	validate_range(Y, RES_Y, "y");
}

double GridSpec::step_x() const { return (X.HIGH - X.LOW) / (RES_X - 1); }
double GridSpec::step_y() const { return (Y.HIGH - Y.LOW) / (RES_Y - 1); }

double GridSpec::x_at(int ix) const { return ix == RES_X - 1 ? X.HIGH : X.LOW + ix * step_x(); }
double GridSpec::y_at(int iy) const { return iy == RES_Y - 1 ? Y.HIGH : Y.LOW + iy * step_y(); }

std::vector<double> sample_grid(const Function2D &f, const GridSpec &spec) {
	spec.validate();
	std::vector<double> values;
	values.reserve(static_cast<size_t>(spec.RES_X) * spec.RES_Y);
	for (int iy = 0; iy < spec.RES_Y; iy++) {
		for (int ix = 0; ix < spec.RES_X; ix++) {
			values.push_back(f(spec.x_at(ix), spec.y_at(iy)));
		}
	}
	return values;
}

}  // namespace graph3d
