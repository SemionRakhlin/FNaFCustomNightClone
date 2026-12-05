#pragma once

#include <string>

class Power {
private:
    float energyAmount = 100;
    float timer = 0;
    float baseInterval = 7.0;

public:
    Power() {
        energyAmount = 100.0;
    }
    void update(float dt, int spendAmount) {
        if (energyAmount > 0) {
            timer += dt;
            float currentInterval = baseInterval / (1 + spendAmount);

            if (timer >= currentInterval) {
                energyAmount--;
                timer = 0;
            }
        }

        if (energyAmount < 0) energyAmount = 0;
    }

    float getAmount() const { return energyAmount; }
};
