#include "SFML/Graphics.hpp"
#include "office.h"
#include "Button.h"
#include "Door.h"
#include <algorithm>

using namespace sf;

int main()
{
    RenderWindow window(VideoMode(960, 540), "Custom Night");

    Texture office_image;
    office_image.loadFromFile("External/Office/office_image.png");
    Office MainOffice(office_image, window);

    Vector2u textureSize = office_image.getSize();
    Vector2u windowSize = window.getSize();

    float halfViewX = windowSize.x / 2.0f;
    float halfViewY = windowSize.y / 2.0f;

    float minX = halfViewX;
    float maxX = textureSize.x - halfViewX;
    float minY = halfViewY;
    float maxY = textureSize.y - halfViewY;

    View Camera(FloatRect({ 0.f, 0.f }, { 960.f, 540.f }));
    Camera.setCenter(windowSize.x / 2.0f, windowSize.y / 2.0f);



    // button logic

    Texture RightButtonSpritesheet;
    RightButtonSpritesheet.loadFromFile("External/Office/right_door_button.png");
    Texture LeftButtonSpritesheet;
    LeftButtonSpritesheet.loadFromFile("External/Office/left_door_button.png");

    Button rightDoorButton(RightButtonSpritesheet, window, Vector2f(903, 301));
    Button leftDoorButton(LeftButtonSpritesheet, window, Vector2f(100, 300));


    // door logic

    Texture rightDoorTexture;
    rightDoorTexture.loadFromFile("External/Office/right_door.png");

    Texture leftDoorTexture;
    leftDoorTexture.loadFromFile("External/Office/left_door.png");

    Door RightDoor(rightDoorTexture, window, Vector2f(827, 334));
    Door LeftDoor(leftDoorTexture, window, Vector2f(173, 317));

    bool rightDoorClosed = false;
    bool leftDoorClosed = false;

    Clock clock;
    bool wasMousePressed = false;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        Event event;
        Vector2i pixelPos = Mouse::getPosition(window);
        Vector2f worldPos = window.mapPixelToCoords(pixelPos, Camera);

        bool isMousePressed = false;

        while (window.pollEvent(event))
        {
            Vector2i mousePos = Mouse::getPosition(window);
            float desiredX = (windowSize.x / 2.0f) + (mousePos.x / 48.0f);
            float desiredY = (windowSize.y / 2.0f) + (mousePos.y / 48.0f);

            desiredX = std::clamp(desiredX, minX, maxX);
            desiredY = std::clamp(desiredY, minY, maxY);

            Camera.setCenter(desiredX, desiredY);
            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left) {
                isMousePressed = true;
            }
            if (event.type == sf::Event::Closed)
                window.close();
            else if (event.type == Event::KeyPressed)
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();

        }

        if (isMousePressed && !wasMousePressed) {
            rightDoorButton.handleClick(worldPos);
            leftDoorButton.handleClick(worldPos);
        }
        if (rightDoorClosed) {
            RightDoor.playCloseAnimation();
        }
        else {
            RightDoor.playOpenAnimation();
        }

        if (leftDoorClosed) {
            LeftDoor.playCloseAnimation();
        }
        else {
            LeftDoor.playOpenAnimation();
        }

        rightDoorClosed = rightDoorButton.getButtonState();
        leftDoorClosed = leftDoorButton.getButtonState();
        rightDoorButton.update(dt);
        leftDoorButton.update(dt);

        RightDoor.update(dt);
        LeftDoor.update(dt);

        window.clear();
        window.setView(Camera);
        MainOffice.draw();
        RightDoor.draw();
        LeftDoor.draw();
        rightDoorButton.draw();
        leftDoorButton.draw();
        window.display();

        wasMousePressed = isMousePressed;
    }

    return 0;
}