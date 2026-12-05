#pragma once
#include "SFML/Graphics.hpp"

class TabletAnim {
private:
    sf::Texture tabletTexture;
    sf::Sprite tabletSprite;
    sf::IntRect frameRect;
    sf::RenderWindow& window;
    int frameCount;
    int currentFrame;
    float frameTime;
    float timer;

    bool isAnimating;
    bool isOpening;
    bool isClosing;
    bool isPlaying;

public:
    TabletAnim(sf::RenderWindow& wnd) : window(wnd), frameCount(7), currentFrame(0), frameTime(0.05), timer(0), isAnimating(false), isOpening(false), isClosing(false), isPlaying(false){
        tabletTexture.loadFromFile("External/Cameras/tablet.png");
        int frameWidth = tabletTexture.getSize().x / frameCount;
        int frameHeight = tabletTexture.getSize().y;
        tabletSprite.setTexture(tabletTexture);
        frameRect = sf::IntRect(0, 0, frameWidth, frameHeight);
        tabletSprite.setTextureRect(frameRect);

    }

    void playOpenAnim() {
        isClosing = false;
        if (isOpening && !isAnimating && currentFrame == frameCount - 1) return;

        isOpening = true;
        isAnimating = true;
    }

    void playCloseAnim() {
        isOpening = false;
        if (isClosing && !isAnimating && currentFrame == 0) return;

        isClosing = true;
        isAnimating = true;
    }

    void update(float dt) {
        if (!isAnimating) return;

        timer += dt;
        if (timer >= frameTime) {
            timer = 0;

            if (isOpening) {
                if (currentFrame < frameCount - 1) {
                    currentFrame++;
                }
                else {
                    isAnimating = false;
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
            tabletSprite.setTextureRect(frameRect);
        }
    }

    void finishOpening() {
        isAnimating = false;
        isOpening = false;
        currentFrame = 0;
        frameRect.left = 0;
        tabletSprite.setTextureRect(frameRect);
        timer = 0;
    }

    void finishClosing() {
        isAnimating = false;
        isClosing = true;
        currentFrame = frameCount - 1;
        frameRect.left = currentFrame * frameRect.width;
        tabletSprite.setTextureRect(frameRect);
        timer = 0;
    }

    void draw() {
        window.draw(tabletSprite);
    }

    bool isDone() const { return !isAnimating; }

    void reset() {
        isAnimating = false;
        currentFrame = 0;
        timer = 0;
    }

    TabletAnim& operator=(const TabletAnim&) = delete;
    TabletAnim(const TabletAnim&) = delete;
};