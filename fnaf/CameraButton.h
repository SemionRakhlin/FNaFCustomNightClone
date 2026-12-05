#pragma once
#include "SFML/Graphics.hpp"

class CameraButton {
private:
	sf::Sprite ButtonSprite;
	sf::Texture ButtonTexture;
	int id;
	sf::RenderWindow& window;

public:
	CameraButton(sf::RenderWindow& wnd, sf::Vector2f pos, int id) : window(wnd), id(id) {
		ButtonTexture.loadFromFile("External/Cameras/cam_button.png");
		ButtonSprite.setTexture(ButtonTexture);
		ButtonSprite.setPosition(pos);
	}

	bool isPressed(sf::Vector2f mousePos) {
		return ButtonSprite.getGlobalBounds().contains(mousePos);
	}
	void update(sf::Vector2f mousePos) {
		if (isPressed(mousePos)) {
			ButtonTexture.loadFromFile("External/Cameras/cam_button_cur.png");
		}
		else {
			ButtonTexture.loadFromFile("External/Cameras/cam_button.png");
		}
	}

	void draw() {
		window.draw(ButtonSprite);
	}


		
};