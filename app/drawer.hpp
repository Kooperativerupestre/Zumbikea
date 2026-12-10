#pragma once

#include "zumbikea/entities/zombie/zombie.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <vector>

namespace ZApp::Render {
	std::size_t constexpr ZOMBIE_RADIUS = 20;
	std::vector<sf::CircleShape> render_zombies(const Zumbikea::Entities::Zombie::ZombieStorage &zombies);
} // namespace ZApp::Render