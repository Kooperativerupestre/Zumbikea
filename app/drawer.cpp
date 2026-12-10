#include "app/sfml_translations.hpp"

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <app/drawer.hpp>
#include <vector>

namespace ZApp {
	std::vector<sf::CircleShape> Render::render_zombies(const Zumbikea::Entities::Zombie::ZombieStorage &zombies) {
		std::vector<sf::CircleShape> circles;

		const auto references = zombies.get_all_zombies();

		for (const auto &z : references) {
			sf::CircleShape circle{ZOMBIE_RADIUS};
			circle.setPosition(to_sfml_vector(z.get().position));
			circle.setFillColor(sf::Color::Green);
			circles.push_back(std::move(circle));
		}
		return circles;
	}
} // namespace ZApp