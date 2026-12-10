#include "app/drawer.hpp"
#include "zumbikea/entities/zombie/zombie.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <optional>

using Zumbikea::Entities::Zombie::make_zombie;
using Zumbikea::Entities::Zombie::Zombie;
using Zumbikea::Entities::Zombie::ZombieStorage;

int main() {
	sf::RenderWindow window(sf::VideoMode({800U, 600U}), "Zumbikea");

	ZombieStorage zombies;

	zombies.add(make_zombie(std::nullopt, std::nullopt, {500, 200}));

	zombies.add(make_zombie(std::nullopt, std::nullopt, {200, 500}));


	const auto circles_to_draw = ZApp::Render::render_zombies(zombies);


	while (window.isOpen()) {
		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}

		window.clear(sf::Color::Black);
		for (const auto &circle : circles_to_draw) {
			window.draw(circle);
		}
		window.display();
	}
}
