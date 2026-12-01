#pragma once
#include <algorithm>

class Color {
public :
	float r, g, b, a; // normally [0, 1], maybe with hdr it can be more than 1

	Color() : r(0), g(0), b(0), a(0) {}

	Color(const float& rr, const float& gg, const float& bb)
		: r(rr), g(gg), b(bb), a(1.f) {}

	Color(const float& rr, const float& gg, const float& bb, const float& aa)
		: r(rr), g(gg), b(bb), a(aa) {}

	Color(const unsigned char& rr, const unsigned char& gg, const unsigned char& bb,
		const unsigned char& aa) : r(rr / 255.f), g(gg / 255.f), b(bb / 255.f), a(aa / 255.f) {}

	Color operator+(const Color& other) const {
		return { r + other.r, g + other.g, b + other.b, a + other.a };
	}

	Color& operator+=(const Color& other) {
		r += other.r;
		g += other.g;
		b += other.b;
		a += other.a;
		return *this;
	}

	Color operator-(const Color& other) const {
		return { r - other.r, g - other.g, b - other.b, a - other.a };
	}

	Color& operator-=(const Color& other) {
		r -= other.r;
		g -= other.g;
		b -= other.b;
		a -= other.a;
		return *this;
	}

	Color operator*(const Color& other) const {
		return { r * other.r, g * other.g, b * other.b, a * other.a };
	}

	Color& operator*=(const Color& other) {
		r *= other.r;
		g *= other.g;
		b *= other.b;
		a *= other.a;
		return *this;
	}

	Color operator*(const float& val) const {
		return { r * val, g * val, b * val, a * val };
	}

	friend Color operator*(const float& val , const Color& c) {
		return c * val;
	}

	Color& operator*=(const float& val) {
		r *= val;
		g *= val;
		b *= val;
		a *= val;
		return *this;
	}

	Color operator/(const float& val) const {
		return { r / val, g / val, b / val, a / val };
	}

	Color& operator/=(const float& val) {
		r /= val;
		g /= val;
		b /= val;
		a /= val;
		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const Color& c) {
		os << '{' << '\t' << c.r << ",\t" << c.g << ",\t" << c.b << ",\t" << c.a << "\t}\n";
		return os;
	}

	Color ClampTo01() const {
		return {
			std::clamp(r, 0.f, 1.f),
			std::clamp(g, 0.f, 1.f),
			std::clamp(b, 0.f, 1.f),
			std::clamp(a, 0.f, 1.f)
		};
	}
};