#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
private:
    sf::Sprite background;
    sf::Texture bgTexture;
    sf::Font font;
    sf::Text title;
    sf::Text startText;
    sf::Text exitText;
    sf::Text regText;
    sf::Text chooseLang;
    bool isEng = true;
    sf::RenderWindow& window;

public:
    Menu(sf::RenderWindow& wind) : window(wind) {
        bgTexture.loadFromFile("External/Menu/menu_foxy.png");
        background.setTexture(bgTexture);

        font.loadFromFile("External/Fonts/Consolas.ttf");

        title.setFont(font);
        title.setString("CUSTOM NIGHT: SFML EDITION");
        title.setCharacterSize(50);
        title.setPosition(50, 50);

        startText.setFont(font);
        if (isEng) {
            startText.setString("START");
        }
        else {
            startText.setString("НАЧАТЬ");
        }
        
        startText.setCharacterSize(30);
        startText.setPosition(50, 450);

        regText.setFont(font);
        
        regText.setString("ACCOUNT");
        regText.setCharacterSize(30);
        regText.setPosition(440, 450);

        chooseLang.setFont(font);
        chooseLang.setString("Language: ENG");
        chooseLang.setCharacterSize(30);
        chooseLang.setPosition(720, 0);

        exitText.setFont(font);
        exitText.setString("EXIT");
        exitText.setCharacterSize(30);
        exitText.setPosition(850, 450);
    }

    bool isStartPressed(sf::Vector2f mousePos) {
        return startText.getGlobalBounds().contains(mousePos);
    }

    bool isExitPressed(sf::Vector2f mousePos) {
        return exitText.getGlobalBounds().contains(mousePos);
    }

    bool isRegPressed(sf::Vector2f mousePos) {
        return regText.getGlobalBounds().contains(mousePos);
    }

    bool isChooseLangPressed(sf::Vector2f mousePos) {
        return chooseLang.getGlobalBounds().contains(mousePos);
    }

    void swapLang() {
        isEng = !isEng;
        if (isEng) chooseLang.setString("Language: ENG");
        else chooseLang.setString(L"Язык: RU");

        if (isEng) {
            startText.setString("START");
        }
        else {
            startText.setString(L"СТАРТ");
        }

        if (isEng) {
            regText.setString("ACCOUNT");
        }
        else {
            regText.setString(L"АККАУНТ");
        }

        if (isEng) {
            exitText.setString("EXIT");
        }
        else {
            exitText.setString(L"ВЫХОД");
        }
    }

    bool getLang() {
        return isEng;
    }

    void draw() {
        window.draw(background);
        window.draw(title);
        window.draw(startText);
        window.draw(regText);
        window.draw(chooseLang);
        window.draw(exitText);
    }

    void update(sf::Vector2f mousePos) {
        if (isStartPressed(mousePos)) {
            startText.setCharacterSize(32);
            startText.setFillColor(sf::Color::Yellow);
        }
            
        else {
            startText.setCharacterSize(30);
            startText.setFillColor(sf::Color::White);
        }

        if (isRegPressed(mousePos)) {
            regText.setCharacterSize(32);
            regText.setFillColor(sf::Color::Green);
        }
            
        else {
            regText.setCharacterSize(30);
            regText.setFillColor(sf::Color::White);
        }

        if (isExitPressed(mousePos)) {
            exitText.setCharacterSize(32);
            exitText.setFillColor(sf::Color::Red);
        }
            
        else {
            exitText.setCharacterSize(30);
            exitText.setFillColor(sf::Color::White);
        }

            
    }
};