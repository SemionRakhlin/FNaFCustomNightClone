#include "Button.h"

Button::Button(const Texture& tex, RenderWindow& wind, Vector2f pos)
    : buttonTexture(tex)
    , window(wind)
    , frameCount(9)
    , currentFrame(0)
    , frameTime(0.05)
    , timer(0)
    , isAnimating(false)
    , isPressed(false)
    , isPlaying(false) {

    buttonSprite.setTexture(buttonTexture);

    int frameWidth = buttonTexture.getSize().x / frameCount;
    int frameHeight = buttonTexture.getSize().y;

    frameRect = IntRect(0, 0, frameWidth, frameHeight);
    buttonSprite.setTextureRect(frameRect);
    buttonSprite.setPosition(pos);
    buttonSprite.setOrigin(frameWidth / 2.f, frameHeight / 2.f);
}

void Button::playPressAnimation() {
    if (isPressed && !isAnimating) return;

    isPressed = true;
    isAnimating = true;
}

void Button::playReleaseAnimation() {
    if (!isPressed && !isAnimating) return;

    isPressed = false;
    isAnimating = true;
}

void Button::update(float dt) {
    if (!isAnimating) return;

    timer += dt;
    if (timer >= frameTime) {
        timer = 0;

        if (isPressed) {
            // moving to final frame
            if (currentFrame < frameCount - 1) {
                currentFrame++;
            }
            else {
                isAnimating = false; // finished animation
            }
        }
        else {
            // moving to frame 0
            if (currentFrame > 0) {
                currentFrame--;
            }
            else {
                isAnimating = false; // finished animation
            }
        }

        // update frame
        frameRect.left = currentFrame * frameRect.width;
        buttonSprite.setTextureRect(frameRect);
    }
}

void Button::handleClick(const Vector2f& mousePos) {
    if (!isHovered(mousePos)) return;

    if (isPressed) {
        playReleaseAnimation();
    }
    else {
        playPressAnimation();
    }
}

bool Button::isHovered(const Vector2f& mousePos) const {
    return buttonSprite.getGlobalBounds().contains(mousePos.x, mousePos.y);
}

void Button::resetToOpen() {
    isAnimating = false;
    isPressed = false;
    currentFrame = 0;
    frameRect.left = 0;
    buttonSprite.setTextureRect(frameRect);
    timer = 0;
}

void Button::resetToClosed() {
    isAnimating = false;
    isPressed = true;
    currentFrame = frameCount - 1;
    frameRect.left = currentFrame * frameRect.width;
    buttonSprite.setTextureRect(frameRect);
    timer = 0;
}

void Button::draw() {
    window.draw(buttonSprite);
}



FloatRect Button::getGlobalBounds() const {
    return buttonSprite.getGlobalBounds();
}