#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "office.h"
#include "Button.h"
#include "Door.h"
#include "GameState.h"
#include "PlayerAction.h"
#include "Menu.h"
#include "toggle.h"
#include "Cameras.h"
#include "CameraButton.h"
#include "Tablet.h"
#include "brain.h"
#include "custom_night.h"
#include "Power.h"
#include "Clock.h"
#include "Database.h"
#include "Register.h"
#include "Jumpscare.h"
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
#include "Database.h"

using namespace sf;

int main()
{
    // sounds

    Sound scream;
    SoundBuffer scbuffer;
    scbuffer.loadFromFile("External/Jumpscares/fnaf-2-death-scream.mp3");
    scream.setBuffer(scbuffer);

    Music menu;
    const bool menuMusicLoaded = menu.openFromFile("External/Music/menu.ogg");
    if (menuMusicLoaded) {
        menu.setLoop(true);
    }
    bool menuMusicPlaying = false;

    Music offc;
    const bool officeMusicLoaded = offc.openFromFile("External/Music/office.ogg");
    if (officeMusicLoaded) {
        offc.setLoop(true);
    }
    else {
        std::cerr << "Failed to load office music: External/Music/office.ogg" << std::endl;
    }
    bool officeMusicPlaying = false;

    Sound cam;
    SoundBuffer cm;
    cm.loadFromFile("External/Music/open_cam.mp3");
    cam.setBuffer(cm);


    Sound click;
    SoundBuffer clSound;
    clSound.loadFromFile("External/Music/pickupCoin.wav");
    click.setBuffer(clSound);

    Sound door;
    SoundBuffer ds;
    ds.loadFromFile("External/Music/door.mp3");
    door.setBuffer(ds);

    RenderWindow window(VideoMode(960, 540), "Custom Night");
    window.setFramerateLimit(60);
    GameState currentState = GameState::Menu;
    PlayerAction playerState = PlayerAction::Office;

    Brain ai;

    Menu mainMenu(window);

    Toggle toggleButton(window);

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
    View UI(FloatRect({ 0.f, 0.f }, { 960.f, 540.f }));
    Camera.setCenter(windowSize.x / 2.0f, windowSize.y / 2.0f);



    // button logic

    Texture RightButtonSpritesheet;
    RightButtonSpritesheet.loadFromFile("External/Office/right_door_button.png");
    Texture LeftButtonSpritesheet;
    LeftButtonSpritesheet.loadFromFile("External/Office/left_door_button.png");

    Button rightDoorButton(RightButtonSpritesheet, window, Vector2f(903, 301));
    Button leftDoorButton(LeftButtonSpritesheet, window, Vector2f(90, 295));


    // door logic

    Texture rightDoorTexture;
    rightDoorTexture.loadFromFile("External/Office/right_door.png");

    Texture leftDoorTexture;
    leftDoorTexture.loadFromFile("External/Office/left_door.png");

    Door RightDoor(rightDoorTexture, window, Vector2f(827, 334));
    Door LeftDoor(leftDoorTexture, window, Vector2f(173, 317));

    bool rightDoorClosed = false;
    bool leftDoorClosed = false;
    bool prevRightDoorClosed = false;
    bool prevLeftDoorClosed = false;

    Clock clock;
    bool wasMousePressed = false;

    //cameras

    Cameras gameCams(window);
    FloatRect bottomPanel(0, 500, 960, 40);
    bool wasHovering = false;


    //camera buttons

    CameraButton Button1(window, Vector2f(720, 280), 1);
    CameraButton Button2(window, Vector2f(760, 340), 2);
    CameraButton Button3(window, Vector2f(720, 390), 3);
    CameraButton Button4(window, Vector2f(790, 390), 4);

    // map
    Texture mapTexture;
    mapTexture.loadFromFile("External/Cameras/map.png");
    Sprite map(mapTexture);

    map.setPosition(630, 250);

    // tablet animations

    TabletAnim Tablet(window);

    //custom night characters
    Texture FreddyIcon;
    FreddyIcon.loadFromFile("External/Menu/freddy-custom-night.png");
    CustomNight Freddy("Freddy", FreddyIcon, Vector2f(40, 150), window);
    Texture BonnieIcon;
    BonnieIcon.loadFromFile("External/Menu/bonnie-custom-night.png");
    CustomNight Bonnie("Bonnie", BonnieIcon, Vector2f(390, 150), window);
    Texture ChicaIcon;
    ChicaIcon.loadFromFile("External/Menu/chica-custom-night.png");
    CustomNight Chica("Chica", ChicaIcon, Vector2f(730, 150), window);

    // Power

    Font font;
    font.loadFromFile("External/Fonts/Consolas.ttf");

    Power power;

    Text PowerPrint;
    PowerPrint.setCharacterSize(24);
    PowerPrint.setFillColor(Color::White);
    PowerPrint.setFont(font);

    //Clock

    Countdown Time;

    Text TimePrint;
    TimePrint.setCharacterSize(32);
    TimePrint.setFillColor(Color::White);
    TimePrint.setFont(font);

    //Register

    Database db;

    std::string playerName = "";
    int nightScore = 0;

    Text regPrompt;
    regPrompt.setFont(font);
    regPrompt.setString("NAME:");
    regPrompt.setCharacterSize(30);
    regPrompt.setFillColor(sf::Color::White);
    regPrompt.setPosition(250, 200);

    sf::Text regInputText;
    regInputText.setFont(font);
    regInputText.setCharacterSize(35);
    regInputText.setFillColor(sf::Color::Yellow);
    regInputText.setPosition(250, 260);

    bool killedByFreddy = false;
    bool killedByBonnie = false;
    bool killedByChica = false;

    Jumpscare FredJs;
    Jumpscare BonnieJs;
    Jumpscare ChicaJs;
    if (!FredJs.loadAssets("External/Jumpscares/freddyjs.png")) {
        std::cerr << "Freddy jumpscare assets failed to load." << std::endl;
    }
    if (!BonnieJs.loadAssets("External/Jumpscares/bonniejs.png")) {
        std::cerr << "Bonnie jumpscare assets failed to load." << std::endl;
    }
    if (!ChicaJs.loadAssets("External/Jumpscares/chicajs.png")) {
        std::cerr << "Chica jumpscare assets failed to load." << std::endl;
    }

    //reset
    Vector2i pixelPos = Mouse::getPosition(window);
    Vector2f worldPos = window.mapPixelToCoords(pixelPos, Camera);
    auto resetGame = [&]() {
        killedByFreddy = false;
        killedByChica = false;
        killedByBonnie = false;

        FredJs.reset();
        BonnieJs.reset();
        ChicaJs.reset();

        currentState = GameState::Menu;
        playerState = PlayerAction::Office;
        power = Power();
        Time = Countdown();

        rightDoorClosed = false;
        leftDoorClosed = false;
        prevRightDoorClosed = false;
        prevLeftDoorClosed = false;
        RightDoor.resetToOpen();
        LeftDoor.resetToOpen();
        if (rightDoorButton.getButtonState()) rightDoorButton.handleClick(worldPos);
        if (leftDoorButton.getButtonState()) leftDoorButton.handleClick(worldPos);

        ai = Brain();

        Tablet.reset();
        wasHovering = false;

        Camera.setCenter(windowSize.x / 2.0f, windowSize.y / 2.0f);
        };

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        Event event;

        Vector2i pixelPos = Mouse::getPosition(window);
        Vector2f uiPos = window.mapPixelToCoords(pixelPos, UI);
        Vector2f worldPos = window.mapPixelToCoords(pixelPos, Camera);

        bool isLeftClickThisFrame = false;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }

                if (event.key.code == sf::Keyboard::Enter) {
                    if (currentState == GameState::Win || currentState == GameState::GameOver) {
                        resetGame();
                    }
                }
            }

            if (currentState == GameState::Menu) {
                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    if (mainMenu.isStartPressed(uiPos)) {
                        nightScore = Bonnie.getIQ() + Chica.getIQ() + Freddy.getIQ();
                        ai.setAILevels(Bonnie.getIQ(), Chica.getIQ(), Freddy.getIQ());
                        currentState = GameState::Playing;
                    }
                    else if (mainMenu.isExitPressed(uiPos)) {
                        window.close();
                    }
                    else if (mainMenu.isRegPressed(uiPos)) {
                        currentState = GameState::Registration;
                    }
                    else if (mainMenu.isChooseLangPressed(uiPos)) {
                        mainMenu.swapLang();
                    }

                    if (Freddy.decreasePressed(uiPos)) {
                        Freddy.decrease();
                        click.play();
                    }
                    else if (Freddy.increasePressed(uiPos)) {
                        Freddy.increase();
                        click.play();
                    }

                    if (Bonnie.decreasePressed(uiPos)) {
                        Bonnie.decrease();
                        click.play();
                    }
                    else if (Bonnie.increasePressed(uiPos)) {
                        Bonnie.increase();
                        click.play();
                    }

                    if (Chica.decreasePressed(uiPos)) {
                        Chica.decrease();
                        click.play();
                    }
                    else if (Chica.increasePressed(uiPos)) {
                        Chica.increase();
                        click.play();
                    }
                }
            }

            else if (currentState == GameState::Registration) {
                if (event.type == Event::TextEntered) {
                    if (event.text.unicode == 8) {
                        if (!playerName.empty()) {
                            playerName.pop_back();
                            regInputText.setString(playerName + "_");
                        }
                    }
                    else if (event.text.unicode == 13) {
                        if (!playerName.empty()) {
                            db.registerPlayer(playerName);
                            currentState = GameState::Menu;
                        }
                    }
                    else if (event.text.unicode >= 32 && event.text.unicode < 127) {
                        if (playerName.size() < 12) {
                            playerName += static_cast<char>(event.text.unicode);
                            regInputText.setString(playerName + "_");
                        }
                    }
                }
            }

            else if (currentState == GameState::Playing) {
                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    isLeftClickThisFrame = true;

                    if (playerState == PlayerAction::Cameras) {
                        if (Button1.isPressed(uiPos))      gameCams.switchCamera(0, ai);
                        else if (Button2.isPressed(uiPos)) gameCams.switchCamera(1, ai);
                        else if (Button3.isPressed(uiPos)) gameCams.switchCamera(2, ai);
                        else if (Button4.isPressed(uiPos)) gameCams.switchCamera(3, ai);
                    }
                }
            }

        }

        if (menuMusicLoaded) {
            const bool wantMenuMusic = (currentState == GameState::Menu);
            if (wantMenuMusic && !menuMusicPlaying) {
                menu.play();
                menuMusicPlaying = true;
            }
            else if (!wantMenuMusic && menuMusicPlaying) {
                menu.stop();
                menuMusicPlaying = false;
            }
        }

        if (officeMusicLoaded) {
            const bool wantOfficeMusic = (currentState == GameState::Playing);
            if (wantOfficeMusic && !officeMusicPlaying) {
                offc.play();
                officeMusicPlaying = true;
            }
            else if (!wantOfficeMusic && officeMusicPlaying) {
                offc.stop();
                officeMusicPlaying = false;
            }
        }

        if (currentState == GameState::Jumpscare) {
            if (killedByBonnie) {
                BonnieJs.update(dt);
                if (BonnieJs.isFinished()) {
                    currentState = GameState::GameOver;
                }
            }
            else if (killedByChica) {
                ChicaJs.update(dt);
                if (ChicaJs.isFinished()) {
                    currentState = GameState::GameOver;
                }
            }
            else if (killedByFreddy) {
                FredJs.update(dt);
                if (FredJs.isFinished()) {
                    currentState = GameState::GameOver;
                }
            }
        }
        if (currentState == GameState::Menu) {
            mainMenu.update(uiPos);
        }
        else if (currentState == GameState::Playing) {
            float desiredX = (windowSize.x / 2.0f) + (pixelPos.x / 48.0f);
            float desiredY = (windowSize.y / 2.0f) + (pixelPos.y / 48.0f);
            desiredX = std::clamp(desiredX, minX, maxX);
            desiredY = std::clamp(desiredY, minY, maxY);
            Camera.setCenter(desiredX, desiredY);

            bool isHoveringNow = toggleButton.isHovered(uiPos);
            if (isHoveringNow && !wasHovering) {
                if (playerState == PlayerAction::Office) {
                    playerState = PlayerAction::OpeningTablet;
                    cam.play();
                    Tablet.playOpenAnim();
                }
                else if (playerState == PlayerAction::Cameras) {
                    playerState = PlayerAction::ClosingTablet;
                    Tablet.playCloseAnim();
                    cam.play();
                }
            }
            wasHovering = isHoveringNow;


            if (playerState == PlayerAction::OpeningTablet && Tablet.isDone()) {
                playerState = PlayerAction::Cameras;
            }
            else if (playerState == PlayerAction::ClosingTablet && Tablet.isDone()) {
                playerState = PlayerAction::Office;
            }

            if (isLeftClickThisFrame && !wasMousePressed) {
                rightDoorButton.handleClick(worldPos);
                leftDoorButton.handleClick(worldPos);
            }
            wasMousePressed = isLeftClickThisFrame;

            rightDoorClosed = rightDoorButton.getButtonState();
            leftDoorClosed = leftDoorButton.getButtonState();

            if (rightDoorClosed != prevRightDoorClosed) {
                if (rightDoorClosed) {
                    RightDoor.playCloseAnimation();
                }
                else {
                    RightDoor.playOpenAnimation();
                }
                door.play();
                prevRightDoorClosed = rightDoorClosed;
            }

            if (leftDoorClosed != prevLeftDoorClosed) {
                if (leftDoorClosed) {
                    LeftDoor.playCloseAnimation();
                }
                else {
                    LeftDoor.playOpenAnimation();
                }
                door.play();
                prevLeftDoorClosed = leftDoorClosed;
            }

            ai.update(dt);
            rightDoorButton.update(dt);
            leftDoorButton.update(dt);
            Tablet.update(dt);
            RightDoor.update(dt);
            LeftDoor.update(dt);

            int currentUsage = 0;
            if (leftDoorClosed) currentUsage++;
            if (rightDoorClosed) currentUsage++;
            if (playerState == PlayerAction::Cameras) currentUsage++;

            power.update(dt, currentUsage);
            PowerPrint.setString("Power: " + std::to_string((int)power.getAmount()) + "%");

            Time.update(dt);
            TimePrint.setString(std::to_string(Time.getTime()) + ":00 AM");
            TimePrint.setPosition(820, 0);
            if (power.getAmount() == 0) currentState = GameState::GameOver;
            if (Time.getTime() == 6 && currentState == GameState::Playing) {
                if (!playerName.empty()) {
                    db.saveScore(playerName, nightScore);
                }
                currentState = GameState::Win;
            }
            if (ai.getRoom("Bonnie") == 99) {
                if (leftDoorClosed) ai.repel("Bonnie");
                else if (ai.incrementDoorTimer("Bonnie", dt)) {
                    killedByBonnie = true;
                    BonnieJs.trigger();
                    scream.play();
                    currentState = GameState::Jumpscare;
                }
            }

            if (ai.getRoom("Chica") == 88) {
                if (rightDoorClosed) ai.repel("Chica");
                else if (ai.incrementDoorTimer("Chica", dt)) {
                    killedByChica = true;
                    ChicaJs.trigger();
                    scream.play();
                    currentState = GameState::Jumpscare;
                }
            }

            if (ai.getRoom("Freddy") == 88) {
                if (rightDoorClosed) ai.repel("Freddy");
                else if (ai.incrementDoorTimer("Freddy", dt)) {
                    killedByFreddy = true;
                    FredJs.trigger();
                    scream.play();
                    std::cout << "you were killed by freddy";
                    currentState = GameState::Jumpscare;
                }
            }
            else if (ai.getRoom("Freddy") == 99) {
                if (leftDoorClosed) ai.repel("Freddy");
                else if (ai.incrementDoorTimer("Freddy", dt)) {
                    killedByFreddy = true;
                    FredJs.trigger();
                    scream.play();
                    std::cout << "you were killed by freddy";
                    currentState = GameState::Jumpscare;
                }
            }
        }

        window.clear();

        if (currentState == GameState::Menu) {
            mainMenu.draw();
            Freddy.draw();
            Bonnie.draw();
            Chica.draw();
        }
        else if (currentState == GameState::Registration) {
            window.clear(sf::Color::Black);
            window.draw(regPrompt);
            window.draw(regInputText);
        }
        else if (currentState == GameState::Win) {
            window.clear(sf::Color::Blue);
            sf::String winText = L"6 AM\n";
            winText += L"Счет ночи: ";
            winText += std::to_wstring(nightScore);
            if (!playerName.empty()) {
                winText += L"\nСохранено: ";
                winText += playerName;
            }
            winText += L"\nНажмите Enter чтобы вернуться в меню";
            sf::Text winMessage(winText, font, 28);
            winMessage.setPosition(200, 180);
            winMessage.setFillColor(sf::Color::Green);
            window.draw(winMessage);
        }
        else if (currentState == GameState::GameOver) {
            window.clear(sf::Color::Black);
            sf::Text loseMessage(L"ИГРА ОКОНЧЕНА\nНажмите Enter чтобы вернуться в меню", font, 35);
            loseMessage.setPosition(250, 220);
            loseMessage.setFillColor(sf::Color::Red);
            window.draw(loseMessage);
        }

        else if (currentState == GameState::Playing) {
            if (playerState == PlayerAction::Office) {
                window.setView(Camera);
                MainOffice.draw();
                RightDoor.draw();
                LeftDoor.draw();
                rightDoorButton.draw();
                leftDoorButton.draw();
            }
            else if (playerState == PlayerAction::OpeningTablet || playerState == PlayerAction::ClosingTablet) {
                window.setView(Camera);
                MainOffice.draw();
                RightDoor.draw();
                LeftDoor.draw();
                rightDoorButton.draw();
                leftDoorButton.draw();
                window.setView(UI);
                Tablet.draw();
            }
            else if (playerState == PlayerAction::Cameras) {
                window.setView(UI);
                Button1.update(uiPos);
                Button2.update(uiPos);
                Button3.update(uiPos);
                Button4.update(uiPos);

                gameCams.refreshView(ai);
                gameCams.draw();
                window.draw(map);

                Button1.draw();
                Button2.draw();
                Button3.draw();
                Button4.draw();
            }

            window.setView(UI);
            toggleButton.draw();
            window.draw(PowerPrint);
            window.draw(TimePrint);
        }
        else if (currentState == GameState::Jumpscare) {
            window.setView(UI);
            if (killedByBonnie) {
                BonnieJs.draw(window);
            }
            else if (killedByChica) {
                ChicaJs.draw(window);
            }
            else if (killedByFreddy) {
                FredJs.draw(window);
            }
        }

        window.display();
    }
    return 0;
}