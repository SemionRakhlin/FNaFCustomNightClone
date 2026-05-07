#include "Door.h"

Door::Door(const Texture& tex, RenderWindow& wind, Vector2f pos)
    : doorTexture(tex)
    , window(wind)
    , frameCount(9)
    , currentFrame(0)
    , frameTime(0.05)
    , timer(0)
    , isAnimating(false)
    , isClosed(false)
    , isPlaying(false) {

    doorSprite.setTexture(doorTexture);

    int frameWidth = doorTexture.getSize().x / frameCount;
    int frameHeight = doorTexture.getSize().y;

    frameRect = IntRect(0, 0, frameWidth, frameHeight);
    doorSprite.setTextureRect(frameRect);
    doorSprite.setPosition(pos);
    doorSprite.setOrigin(frameWidth / 2.f, frameHeight / 2.f);
}

void Door::playCloseAnimation() {
    if (isClosed && !isAnimating) return;

    isClosed = true;
    isAnimating = true;
}

void Door::playOpenAnimation() {
    if (!isClosed && !isAnimating) return;

    isClosed = false;
    isAnimating = true;
}

void Door::update(float dt) {
    if (!isAnimating) return;

    timer += dt;
    if (timer >= frameTime) {
        timer = 0;

        if (isClosed) {
            if (currentFrame < frameCount - 1) {
                currentFrame++;
            }
            else {
                isAnimating = false; // anim finished
            }
        }
        else {
            if (currentFrame > 0) {
                currentFrame--;
            }
            else {
                isAnimating = false;
            }
        }

        frameRect.left = currentFrame * frameRect.width;
        doorSprite.setTextureRect(frameRect);
    }
}


void Door::resetToOpen() {
    isAnimating = false;
    isClosed = false;
    currentFrame = 0;
    frameRect.left = 0;
    doorSprite.setTextureRect(frameRect);
    timer = 0;
}

void Door::resetToClosed() {
    isAnimating = false;
    isClosed = true;
    currentFrame = frameCount - 1;
    frameRect.left = currentFrame * frameRect.width;
    doorSprite.setTextureRect(frameRect);
    timer = 0;
}

void Door::draw() {
    window.draw(doorSprite);
}
