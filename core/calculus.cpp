#include "calculus.h"

#include <cmath>
#include <sstream>
#include <stdexcept>

namespace graph3d {

// ---- #9 ----
double partial(const Function2D &f, Axis w, double x, double y, double h) {
	if (!(h > 0)) {
		throw std::invalid_argument("h must be positive");
	}
	if (w == Axis::X) {
		return (f(x + h, y) - f(x - h, y)) / (2 * h);
	}
	return (f(x, y + h) - f(x, y - h)) / (2 * h);
}

std::vector<double> partial_grid(const Function2D &f, Axis w, const GridSpec &spec) {
	return sample_grid([&](double x, double y) { return partial(f, w, x, y); }, spec);
}

std::string TangentPlane::equation() const {
	std::ostringstream out;
	out.precision(4);
	out << "z = " << Z0 << " + " << FX << " (x - " << X0 << ") + " << FY << " (y - " << Y0 << ")";
	return out.str();
}

TangentPlane tangent_plane(const Function2D &f, double x0, double y0, double h) {
	return {x0, y0, f(x0, y0), partial(f, Axis::X, x0, y0, h), partial(f, Axis::Y, x0, y0, h)};
}

// ---- #8 ----
double surface_area(const Function2D &f, const GridSpec &spec) {
	spec.validate();
	double dx = spec.step_x(), dy = spec.step_y(), total = 0;
	for (int iy = 0; iy < spec.RES_Y - 1; iy++) {
		for (int ix = 0; ix < spec.RES_X - 1; ix++) {
			double mx = spec.X.LOW + (ix + 0.5) * dx;
			double my = spec.Y.LOW + (iy + 0.5) * dy;
			double fx = partial(f, Axis::X, mx, my, dx * 1e-3);
			double fy = partial(f, Axis::Y, mx, my, dy * 1e-3);
			total += std::sqrt(1 + fx * fx + fy * fy) * dx * dy;
		}
	}
	return total;
}

// ---- #10 / #11 ----
static void check3(const Range &r, int res) {
	if (!std::isfinite(r.LOW) || !std::isfinite(r.HIGH) || !(r.HIGH > r.LOW) || res < 2) {
		throw std::invalid_argument("each axis needs a finite range with HIGH > LOW and resolution >= 2");
	}
}
void Grid3Spec::validate() const {
	check3(X, RES_X);
	check3(Y, RES_Y);
	check3(Z, RES_Z);
}
double Grid3Spec::step_x() const { return (X.HIGH - X.LOW) / (RES_X - 1); }
double Grid3Spec::step_y() const { return (Y.HIGH - Y.LOW) / (RES_Y - 1); }
double Grid3Spec::step_z() const { return (Z.HIGH - Z.LOW) / (RES_Z - 1); }

std::vector<double> sample_grid3(const Function3D &f, const Grid3Spec &s) {
	s.validate();
	std::vector<double> out;
	out.reserve(static_cast<size_t>(s.RES_X) * s.RES_Y * s.RES_Z);
	for (int iz = 0; iz < s.RES_Z; iz++) {
		double z = iz == s.RES_Z - 1 ? s.Z.HIGH : s.Z.LOW + iz * s.step_z();
		for (int iy = 0; iy < s.RES_Y; iy++) {
			double y = iy == s.RES_Y - 1 ? s.Y.HIGH : s.Y.LOW + iy * s.step_y();
			for (int ix = 0; ix < s.RES_X; ix++) {
				double x = ix == s.RES_X - 1 ? s.X.HIGH : s.X.LOW + ix * s.step_x();
				out.push_back(f(x, y, z));
			}
		}
	}
	return out;
}

double triple_integral(const Function3D &f, const Grid3Spec &s) {
	s.validate();
	double dx = s.step_x(), dy = s.step_y(), dz = s.step_z(), total = 0;
	for (int iz = 0; iz < s.RES_Z - 1; iz++) {
		for (int iy = 0; iy < s.RES_Y - 1; iy++) {
			for (int ix = 0; ix < s.RES_X - 1; ix++) {
				total += f(s.X.LOW + (ix + 0.5) * dx, s.Y.LOW + (iy + 0.5) * dy, s.Z.LOW + (iz + 0.5) * dz);
			}
		}
	}
	return total * dx * dy * dz;
}

// ---- #12 ----
double Slider::value_at(int index) const {
	if (STEPS < 2 || !(R.HIGH > R.LOW)) {
		throw std::invalid_argument("slider needs STEPS >= 2 and HIGH > LOW");
	}
	if (index < 0) index = 0;
	if (index > STEPS - 1) index = STEPS - 1;
	return index == STEPS - 1 ? R.HIGH : R.LOW + index * (R.HIGH - R.LOW) / (STEPS - 1);
}

double Slider::playback(double elapsed, double seconds_per_pass, bool loop) const {
	if (!(seconds_per_pass > 0) || !(R.HIGH > R.LOW)) {
		throw std::invalid_argument("playback needs seconds_per_pass > 0 and HIGH > LOW");
	}
	double phase = elapsed / seconds_per_pass;
	if (phase < 0) phase = 0;
	phase = loop ? phase - std::floor(phase) : std::fmin(phase, 1.0);
	return R.LOW + phase * (R.HIGH - R.LOW);
}

std::vector<double> sample_grid3_at(const Function4D &f, const Grid3Spec &spec, double t) {
	return sample_grid3([&](double x, double y, double z) { return f(x, y, z, t); }, spec);
}

}  // namespace graph3d
