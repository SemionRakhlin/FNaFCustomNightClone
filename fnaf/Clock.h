#pragma once

class Countdown {
private:
    int currentTime = 0;
    float timer = 0;
    float baseInterval = 60.0;

public:
    Countdown() {}

    void update(float dt) {
        if (currentTime < 6) {
            timer += dt;
            while (timer >= baseInterval) {
                timer -= baseInterval;
                currentTime++;
                if (currentTime >= 6) break;
            }
        }
    }

    int getTime() const {
        return currentTime;
    }
};