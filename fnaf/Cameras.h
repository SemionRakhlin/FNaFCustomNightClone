#pragma once
#include "SFML/Graphics.hpp"
#include "Brain.h" // You must include your AI logic here

class Cameras {
private:
    sf::Sprite camSprite;
    sf::Texture currentTexture; // We load this dynamically now
    sf::RenderWindow& window;
    int activeCam = 0;

public:
    Cameras(sf::RenderWindow& wnd) : window(wnd) {}

    void switchCamera(int id, Brain& ai) {
        activeCam = id;
        refreshView(ai);
    }

    void refreshView(Brain& ai) {
        RoomState state = ai.getRoomState(activeCam);
        std::string filename = "External/Cameras/";
        if (activeCam == 0) { //stage
            if (state.hasFreddy && state.hasBonnie && state.hasChica) filename += "stage_freddy_bonnie_chica.png";
            else if (state.hasFreddy && state.hasChica) filename += "stage_freddy_chica.png";
            else if (state.hasFreddy && state.hasBonnie) filename += "stage_freddy_bonnie.png";
            else if (state.hasFreddy) filename += "stage_freddy.png";
            else filename += "stage.png";
        }
        else if (activeCam == 1) { // dining hall
            if (state.hasBonnie && state.hasChica) filename += "dining_hall_bonnie_chica.png";
            else if (state.hasBonnie) filename += "dining_hall_bonnie.png";
            else if (state.hasChica) filename += "dining_hall_chica.png";
            else filename += "dining_hall.png";
        }

        else if (activeCam == 2) { // west hall
            if (state.hasBonnie) filename += "west_hall_bonnie.png";
            else if (state.hasFreddy) filename += "west_hall_freddy.png";
            else filename += "west_hall.png";
        }
        else if (activeCam == 3) { // east hall
            if (state.hasChica) filename += "east_hall_chica.png";
            else if (state.hasFreddy) filename += "east_hall_freddy.png";
            else filename += "east_hall.png";
        }

        currentTexture.loadFromFile(filename);
        camSprite.setTexture(currentTexture);
    }

    void draw() {
        window.draw(camSprite);
    }
};