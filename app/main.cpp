#include <SFML/Graphics.hpp>

int main() {
	sf::RenderWindow window(sf::VideoMode({800U, 600U}), "Zumbikea");

	while (window.isOpen()) {
		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}

		window.clear();
		window.display();
	}
}
