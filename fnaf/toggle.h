#pragma once
#include "SFML/Graphics.hpp"
class Toggle {
private:
	sf::Sprite toggleButtonSprite;
	sf::Texture toggleButtonTexture;
	sf::RenderWindow& window;

public:
	Toggle(sf::RenderWindow& wnd) : window(wnd) {
		toggleButtonTexture.loadFromFile("External/Cameras/toggleTexture.png");
		toggleButtonSprite.setTexture(toggleButtonTexture);
		toggleButtonSprite.setPosition(270, 480);
	}

	bool isHovered(sf::Vector2f mousePos) {
		return toggleButtonSprite.getGlobalBounds().contains(mousePos);
	}

	void draw() {
		window.draw(toggleButtonSprite);
	}
};