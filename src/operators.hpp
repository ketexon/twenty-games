#pragma once

#include <raylib.h>

constexpr Color operator*(const Color& c, float scalar) {
	return Color {
		static_cast<unsigned char>(c.r * scalar),
		static_cast<unsigned char>(c.g * scalar),
		static_cast<unsigned char>(c.b * scalar),
		c.a
	};
}

constexpr Color operator*(const Color& a, const Color& b) {
	return Color {
		static_cast<unsigned char>(a.r * b.r / 255),
		static_cast<unsigned char>(a.g * b.g / 255),
		static_cast<unsigned char>(a.b * b.b / 255),
		static_cast<unsigned char>(a.a * b.a / 255)
	};
}