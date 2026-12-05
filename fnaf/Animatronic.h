#pragma once
#include <string>
#include <vector>

struct Animatronic {
    std::string name;
    int aiLevel;
    int currentRoom;
    std::vector<int> path;
    int pathIndex = 0;

    float moveTimer = 0.f;
    float moveInterval = 5.0f;

    float doorTimer = 0.f;
    float doorLimit = 6.0f;

    void move() {
        if (pathIndex < path.size() - 1) {
            pathIndex++;
            currentRoom = path[pathIndex];
        }
    }

    void setIQ(int iq) {
        aiLevel = iq;
    }
};

struct RoomState {
    bool hasFreddy = false;
    bool hasBonnie = false;
    bool hasChica = false;
};

