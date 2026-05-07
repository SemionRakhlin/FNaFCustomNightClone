#pragma once

#include "SFML/Graphics.hpp"
using namespace sf;

class Office {
private:
    Texture officeTexture;
    RenderWindow& window;
    Sprite officeSprite;

public:
    Office(Texture txtr, RenderWindow& wind) : officeTexture(txtr), window(wind) {
        officeSprite.setTexture(officeTexture);
    }

    void draw() {
        window.draw(officeSprite);
    }
};