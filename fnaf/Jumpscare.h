#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

class Jumpscare {
private:
    sf::Texture sheet;
    sf::Sprite sprite;

    const int frameWidth = 960;
    const int frameHeight = 540;
    int frameCount = 0;

    int currentFrame = 0;
    float frameTimer = 0.0f;
    float frameDuration = 0.035f;
    bool active = false;
    bool finished = false;

    void setFrame(int index) {
        if (frameCount == 0) return;
        currentFrame = index;
        sprite.setTextureRect(sf::IntRect(
            currentFrame * frameWidth, 0, frameWidth, frameHeight));
    }

public:
    Jumpscare() {}

    bool loadAssets(const std::string& spritesheetPath) {
        if (!sheet.loadFromFile(spritesheetPath)) {
            std::cerr << "CRITICAL ERROR: Failed to load: " << spritesheetPath << std::endl;
            frameCount = 0;
            return false;
        }

        frameCount = static_cast<int>(sheet.getSize().x / frameWidth);
        if (frameCount == 0) {
            std::cerr << "CRITICAL ERROR: Spritesheet too narrow (need at least "
                << frameWidth << "px wide): " << spritesheetPath << std::endl;
            return false;
        }

        sprite.setTexture(sheet);
        setFrame(0);
        return true;
    }

    bool isLoaded() const { return frameCount > 0; }

    void trigger() {
        active = true;
        finished = false;
        frameTimer = 0.0f;
        setFrame(0);
    }

    void update(float dt) {
        if (!active || finished || frameCount == 0) return;

        frameTimer += dt;
        while (frameTimer >= frameDuration) {
            frameTimer -= frameDuration;
            currentFrame++;

            if (currentFrame >= frameCount) {
                active = false;
                finished = true;
                break;
            }
            setFrame(currentFrame);
        }
    }

    bool isActive() const { return active; }
    bool isFinished() const { return finished; }

    void reset() {
        active = false;
        finished = false;
        frameTimer = 0.0f;
        setFrame(0);
    }

    void draw(sf::RenderWindow& window) {
        if (active) {
            window.draw(sprite);
        }
    }
};
