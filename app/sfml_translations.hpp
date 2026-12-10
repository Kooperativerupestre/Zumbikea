#pragma once

#include "zumbikea/math/vec.hpp"

#include <SFML/System/Vector2.hpp>

namespace ZApp {
	sf::Vector2f to_sfml_vector(const Zumbikea::Math::Vec2 &vec) {
		return {static_cast<float>(vec.x), static_cast<float>(vec.y)};
	}
} // namespace ZApp