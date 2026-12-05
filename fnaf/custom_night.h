#pragma once
#include "SFML/Graphics.hpp"

class CustomNight {
private:
	int iq = 0;
	sf::Sprite Icon;
	std::string Name;
	sf::Font font;
	sf::Text textName;
	sf::Text increaseIQ;
	sf::Text decreaseIQ;
	sf::Text currentIq;
	sf::RenderWindow& window;

public:
	CustomNight(std::string Nm, sf::Texture& Ic, sf::Vector2f pos, sf::RenderWindow& wnd): Name(Nm), window(wnd){
		Icon.setTexture(Ic);
		Icon.setPosition(pos);
		textName.setFont(font);
		textName.setCharacterSize(20);
		textName.setString(Name);
		textName.setPosition((Icon.getPosition().x + 60), (Icon.getPosition().y + 210));
		font.loadFromFile("External/Fonts/Consolas.ttf");
		increaseIQ.setFont(font);
		decreaseIQ.setFont(font);
		increaseIQ.setCharacterSize(30);
		decreaseIQ.setCharacterSize(30);
		increaseIQ.setString(">");
		decreaseIQ.setString("<");

		increaseIQ.setPosition((textName.getPosition().x + 100), (textName.getPosition().y));
		decreaseIQ.setPosition((textName.getPosition().x - 50), (textName.getPosition().y));
		currentIq.setFont(font);
		currentIq.setCharacterSize(30);
		currentIq.setString(std::to_string(iq));
		currentIq.setPosition((textName.getPosition().x + 35), (textName.getPosition().y + 35));

		
		
	}

	bool increasePressed(sf::Vector2f mousePos) {
		return increaseIQ.getGlobalBounds().contains(mousePos);
	}
	bool decreasePressed(sf::Vector2f mousePos) {
		return decreaseIQ.getGlobalBounds().contains(mousePos);
	}

	void increase() {
		iq++;
		if (iq > 5) iq = 0;
		currentIq.setString(std::to_string(iq));
	}

	void decrease() {
		iq--;
		if (iq < 0) iq = 5;
		currentIq.setString(std::to_string(iq));
	}

	void draw() {
		window.draw(Icon);
		window.draw(textName);
		window.draw(increaseIQ);
		window.draw(decreaseIQ);
		window.draw(currentIq);
	}
	

	int getIQ() {
		return iq;
	}

};