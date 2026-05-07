#pragma once

#include "SFML/Graphics.hpp"

using namespace sf;

class Door {
private:
    Texture doorTexture;
    Sprite doorSprite;
    IntRect frameRect;
    RenderWindow& window;
    int frameCount;
    int currentFrame;
    float frameTime;
    float timer;

    bool isAnimating;
    bool isClosed;
    bool isPlaying;

public:
    Door(const Texture& tex, RenderWindow& wind, Vector2f pos);

    void update(float dt);
    void draw();

    void playCloseAnimation();   // forward
    void playOpenAnimation(); // backward

    bool getDoorState() const { return isClosed; }  // is closed

    void resetToOpen();  // 1st frame
    void resetToClosed(); // last frame
};