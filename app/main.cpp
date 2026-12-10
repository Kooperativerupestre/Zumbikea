#include "app/drawer.hpp"
#include "zumbikea/entities/zombie/zombie.hpp"
#include "zumbikea/runner/runner.hpp"
#include "zumbikea/world/world.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Clock.hpp>
#include <optional>
#include <utility>

using Zumbikea::Entities::Zombie::make_zombie;

int main() {
	sf::RenderWindow window(sf::VideoMode({800U, 600U}), "Zumbikea");

	Zumbikea::World::World world;
	world.add(make_zombie(std::nullopt, std::nullopt, {500, 200}));

	world.add(make_zombie(std::nullopt, std::nullopt, {200, 500}));

	Zumbikea::Runner::Runner runner{std::move(world)};

	sf::Clock  update_clock;
	sf::Time   time_since_update = sf::Time::Zero;
	const auto update_interval   = sf::seconds(1);

	while (window.isOpen()) {
		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}

		time_since_update += update_clock.restart();
		while (time_since_update >= update_interval) {
			runner.run();
			time_since_update -= update_interval;
		}

		window.clear(sf::Color::Black);
		const auto circles_to_draw = ZApp::Render::render_zombies(runner.get().get_all_zombies());
		for (const auto &circle : circles_to_draw) {
			window.draw(circle);
		}
		window.display();
	}
}
