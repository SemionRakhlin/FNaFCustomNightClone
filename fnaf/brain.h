#pragma once
#include "Animatronic.h"
#include <random>
#include <map>



class Brain {
private:
    std::map<std::string, Animatronic> enemies;

public:
    Brain() {
        enemies["Bonnie"] = { "Bonnie", 0, 0, {0, 1, 2, 99} }; // 99 means at a door
        enemies["Chica"] = { "Chica", 0, 0, {0, 1, 3, 88} }; // same
        enemies["Freddy"] = { "Freddy", 0, 0, {0, 2, 3, 99, 88} };
    }

    void update(float dt) {
        for (auto& pair : enemies) {
            Animatronic& anim = pair.second;
            anim.moveTimer += dt;

            if (anim.moveTimer >= anim.moveInterval) {
                anim.moveTimer = 0;

                if ((rand() % 20) + 1 <= (anim.aiLevel/1.2)) {
                    handleSpecificMove(anim);
                }
            }
        }
    }

    void handleSpecificMove(Animatronic& anim) {

        if (anim.pathIndex >= anim.path.size() - 1) return;

        if (anim.name == "Freddy") {
            if (anim.pathIndex == 0) {
                if (enemies["Bonnie"].currentRoom != 0 && enemies["Chica"].currentRoom != 0) {
                    anim.pathIndex = (rand() % 2 == 0) ? 1 : 2;
                }
            }
            else if (anim.pathIndex == 1) {
                if (enemies["Bonnie"].currentRoom != 2 && enemies["Bonnie"].currentRoom != 99) {
                    anim.pathIndex = 3;
                }
            }
            else if (anim.pathIndex == 2) {
                if (enemies["Chica"].currentRoom != 3 && enemies["Chica"].currentRoom != 88) {
                    anim.pathIndex = 4;
                }
            }
            anim.currentRoom = anim.path[anim.pathIndex];
        }
        else if (anim.name == "Bonnie") {
            //if bonnie is about to move
            int nextRoom = anim.path[anim.pathIndex + 1];
            if (enemies["Freddy"].currentRoom == nextRoom) return;
            anim.move();
        }
        else if (anim.name == "Chica") {
            //if chica is about to move
            int nextRoom = anim.path[anim.pathIndex + 1];
            if (enemies["Freddy"].currentRoom == nextRoom) return;
            anim.move();
        }
    }

    int getRoom(std::string name) { return enemies[name].currentRoom; }

    RoomState getRoomState(int roomID) {
        RoomState state;
        state.hasFreddy = (enemies["Freddy"].currentRoom == roomID);
        state.hasBonnie = (enemies["Bonnie"].currentRoom == roomID);
        state.hasChica = (enemies["Chica"].currentRoom == roomID);
        return state;
    }

    void repel(std::string name) {
        enemies[name].doorTimer = 0;
        int freddyRoom = enemies["Freddy"].currentRoom;
        if (name == "Bonnie") {
            if (freddyRoom == 2 || rand() % 2 != 0) {
                enemies[name].currentRoom = 1;
                enemies[name].pathIndex = 1;
            }
            else {
                enemies[name].currentRoom = 2;
                enemies[name].pathIndex = 2;
            }
        }
        else if (name == "Chica") {
            if (freddyRoom == 3 || rand() % 2 == 0) {
                enemies[name].currentRoom = 1;
                enemies[name].pathIndex = 1;
            }
            else {
                enemies[name].currentRoom = 3;
                enemies[name].pathIndex = 2;
            }
        }
        else if (name == "Freddy") {
            enemies[name].currentRoom = 0;
            enemies[name].pathIndex = 0;
        }
    }

    bool incrementDoorTimer(std::string name, float dt) {
        enemies[name].doorTimer += dt;
        if (enemies[name].doorTimer >= enemies[name].doorLimit) {
            return true;
        }
        return false;
    }

    void resetDoorTimer(std::string name) {
        enemies[name].doorTimer = 0;
    }

    void setAILevels(int bonnieLevel, int chicaLevel, int freddyLevel) {
        enemies["Bonnie"].aiLevel = bonnieLevel;
        enemies["Chica"].aiLevel = chicaLevel;
        enemies["Freddy"].aiLevel = freddyLevel;
    }
};