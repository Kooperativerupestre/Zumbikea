#pragma once

#include <cmath>

namespace Zumbikea::Math {

	class Vec2 {
		public:

			using value_type = double;

			double x = 0.0;
			double y = 0.0;

			// Constructors

			constexpr Vec2() noexcept = default;

			constexpr Vec2(double x, double y) noexcept
				: x{x}
				, y{y} {}

			// Constants

			[[nodiscard]]
			static constexpr Vec2 zero() noexcept {
				return {0.0, 0.0};
			}

			[[nodiscard]]
			static constexpr Vec2 one() noexcept {
				return {1.0, 1.0};
			}

			[[nodiscard]]
			static constexpr Vec2 unit_x() noexcept {
				return {1.0, 0.0};
			}

			[[nodiscard]]
			static constexpr Vec2 unit_y() noexcept {
				return {0.0, 1.0};
			}

			// Arithmetic operators

			[[nodiscard]]
			constexpr Vec2 operator+() const noexcept {
				return *this;
			}

			[[nodiscard]]
			constexpr Vec2 operator-() const noexcept {
				return {-x, -y};
			}

			[[nodiscard]]
			constexpr Vec2 operator+(const Vec2 &other) const noexcept {
				return {x + other.x, y + other.y};
			}

			[[nodiscard]]
			constexpr Vec2 operator-(const Vec2 &other) const noexcept {
				return {x - other.x, y - other.y};
			}

			[[nodiscard]]
			constexpr Vec2 operator*(double scalar) const noexcept {
				return {x * scalar, y * scalar};
			}

			[[nodiscard]]
			constexpr Vec2 operator/(double scalar) const noexcept {
				return {x / scalar, y / scalar};
			}

			constexpr Vec2 &operator+=(const Vec2 &other) noexcept {
				x += other.x;
				y += other.y;
				return *this;
			}

			constexpr Vec2 &operator-=(const Vec2 &other) noexcept {
				x -= other.x;
				y -= other.y;
				return *this;
			}

			constexpr Vec2 &operator*=(double scalar) noexcept {
				x *= scalar;
				y *= scalar;
				return *this;
			}

			constexpr Vec2 &operator/=(double scalar) noexcept {
				x /= scalar;
				y /= scalar;
				return *this;
			}

			[[nodiscard]]
			friend constexpr Vec2 operator*(double scalar, const Vec2 &vector) noexcept {
				return vector * scalar;
			}

			[[nodiscard]]
			constexpr bool operator==(const Vec2 &) const noexcept = default;

			// Vector properties

			[[nodiscard]]
			constexpr bool is_zero() const noexcept {
				return x == 0.0 && y == 0.0;
			}

			[[nodiscard]]
			constexpr double length_squared() const noexcept {
				return x * x + y * y;
			}

			[[nodiscard]]
			double length() const noexcept {
				return std::hypot(x, y);
			}

			// Distance

			[[nodiscard]]
			constexpr double distance_squared(const Vec2 &other) const noexcept {
				return (*this - other).length_squared();
			}

			[[nodiscard]]
			double distance(const Vec2 &other) const noexcept {
				return std::hypot(x - other.x, y - other.y);
			}

			// Vector operations

			[[nodiscard]]
			constexpr double dot(const Vec2 &other) const noexcept {
				return x * other.x + y * other.y;
			}

			// Signed 2D cross product.
			// The result represents the Z component of the 3D cross product.
			[[nodiscard]]
			constexpr double cross(const Vec2 &other) const noexcept {
				return x * other.y - y * other.x;
			}

			[[nodiscard]]
			constexpr Vec2 perpendicular() const noexcept {
				return {-y, x};
			}

			// Normalization

			[[nodiscard]]
			Vec2 normalized() const noexcept {
				const double magnitude = length();

				// A zero vector has no defined direction.
				if (magnitude == 0.0)
					return zero();

				return *this / magnitude;
			}

			void normalize() noexcept {
				*this = normalized();
			}

			[[nodiscard]]
			bool is_normalized(double tolerance = 1e-9) const noexcept {
				return std::abs(length_squared() - 1.0) <= tolerance;
			}

			// Projection

			[[nodiscard]]
			constexpr Vec2 projected_onto(const Vec2 &other) const noexcept {
				const double denominator = other.length_squared();

				// Projection onto a zero vector is undefined.
				if (denominator == 0.0)
					return zero();

				return other * (dot(other) / denominator);
			}

			// Reflection

			[[nodiscard]]
			Vec2 reflected(const Vec2 &normal) const noexcept {
				const Vec2 n = normal.normalized();

				return *this - 2.0 * dot(n) * n;
			}

			// Interpolation

			[[nodiscard]]
			static constexpr Vec2 lerp(const Vec2 &a, const Vec2 &b, double t) noexcept {
				return a + (b - a) * t;
			}

			// Rotation (radians)

			[[nodiscard]]
			Vec2 rotated(double radians) const noexcept {
				const double cosine = std::cos(radians);
				const double sine   = std::sin(radians);

				return {x * cosine - y * sine, x * sine + y * cosine};
			}

			// Angle (radians)

			[[nodiscard]]
			double angle() const noexcept {
				return std::atan2(y, x);
			}

			[[nodiscard]]
			double angle_to(const Vec2 &other) const noexcept {
				return std::atan2(cross(other), dot(other));
			}

			// Length constraints

			[[nodiscard]]
			Vec2 clamped_length(double maximum) const noexcept {
				if (maximum <= 0.0)
					return zero();

				const double magnitude = length();

				if (magnitude <= maximum)
					return *this;

				return *this * (maximum / magnitude);
			}

			[[nodiscard]]
			Vec2 with_length(double magnitude) const noexcept {
				if (magnitude <= 0.0)
					return zero();

				const double current = length();

				if (current == 0.0)
					return zero();

				return *this * (magnitude / current);
			}
	};

} // namespace Zumbikea::Math