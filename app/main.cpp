#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

int main() {
	sf::RenderWindow window(sf::VideoMode({800U, 600U}), "Zumbikea");


	sf::CircleShape circle{50.0f};
	circle.setFillColor(sf::Color::Green);

	const auto bounds = circle.getLocalBounds();
	circle.setOrigin(sf::Vector2f(bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f));

	circle.setPosition({400.f, 300.f});


	while (window.isOpen()) {
		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}

		window.clear(sf::Color::Black);
		window.draw(circle);
		window.display();
	}
}
