#pragma once
#include <stdexcept>
#include <math.h>
#include <iostream>

class Vector_2D {
public:
	double x, y;

	Vector_2D() : x(0), y(0) {}
	Vector_2D(double x, double y) : x(x), y(y) {}

	void print() const {
		std::cout << "(" << x << ", " << y << ")";
	}

	bool is_zero() const {
		return x == 0 && y == 0;
	}

	// -------- OPERATIONS --------
	Vector_2D operator+(const Vector_2D& b) const {
		return Vector_2D(x + b.x, y + b.y);
	}

	Vector_2D& operator+=(const Vector_2D& b) {
		*this = *this + b;
		return *this;
	}
	
	Vector_2D operator-(const Vector_2D& b) const {
		return Vector_2D(x - b.x, y - b.y);
	}

	Vector_2D& operator-=(const Vector_2D& b) {
		*this = *this - b;
		return *this;
	}

	Vector_2D operator*(const double scalar) const {
		return Vector_2D(x * scalar, y * scalar);
	}

	Vector_2D& operator*=(const double scalar)  {
		*this = *this * scalar;
		return *this;
	}

	Vector_2D operator/(const double divisor) const {
		if (divisor == 0) {
			throw std::invalid_argument("dividing vector by 0");
		}
		return Vector_2D(x / divisor, y / divisor);
	}

	Vector_2D& operator/=(const double divisor) {
		*this = *this / divisor;
		return *this;
	}

	Vector_2D operator-() const {
		return Vector_2D(-x, -y);
	}

	// -------- EQUATIONS --------

	double dot(const Vector_2D &b) const {
		return ((x * b.x) + (y * b.y));
	}

	double magnitude() const {
		return (sqrt(x * x + y * y));
	}

	double scalar(const Vector_2D& b) const {
		if (b.is_zero()) {
			throw std::invalid_argument("scalar: dividing by 0");
		}
		return (dot(b) / magnitude());
	}

	Vector_2D unit() const {
		if (this->is_zero()) {
			return Vector_2D(0, 0);
		}
		return Vector_2D(x / magnitude(), y / magnitude());
	}

	// -------- OTHER --------
	Vector_2D& set_zero() {
		x = 0;
		y = 0;

		return *this;
	}

	Vector2 toRaylibVector() const {
		return Vector2{ float(x), float(y) };
	}

};

// add operations in other order so 1 * vector and vector * 1 works