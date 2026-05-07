#pragma once

#include "SFML/Graphics.hpp"

using namespace sf;

class Button {
private:
    Texture buttonTexture;
    Sprite buttonSprite;
    IntRect frameRect;

    RenderWindow& window;

    int frameCount;
    int currentFrame;
    float frameTime;
    float timer;

    bool isAnimating;
    bool isPressed;      // state
    bool isPlaying;

public:
    Button(const Texture& tex, RenderWindow& wind, Vector2f pos);

    void update(float dt);
    void draw();
    void handleClick(const Vector2f& mousePos);
    bool isHovered(const Vector2f& mousePos) const; 

    void playPressAnimation();   // forward
    void playReleaseAnimation(); // backward

    bool getButtonState() const { return isPressed; }  // is pressed

    void resetToOpen();  // 1st frame
    void resetToClosed(); // last frame

    FloatRect getGlobalBounds() const;
};