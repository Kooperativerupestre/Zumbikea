#pragma once

#include "zumbikea/entities/zombie/zombie.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <functional>
#include <vector>

namespace ZApp::Render {
	std::size_t constexpr ZOMBIE_RADIUS = 20;
	std::vector<sf::CircleShape>
	render_zombies(const std::vector<std::reference_wrapper<const Zumbikea::Entities::Zombie::Zombie>> &zombies);
} // namespace ZApp::Render