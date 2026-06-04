#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <vector>

#include "constants.h"
#include "utils.h"
#include "game_object.h"
#include "player_car.h"
#include "enemy_car.h"
#include "coin.h"
#include "speed_boost.h"
#include "invincibility.h"
#include "score_pickup.h"
#include "road.h"
#include "game_settings.h"
#include "UserInterface.h"

// -----------------------------------------------------------------------------
//  Use smart pointers in: UI, Sound and object. Also, all the objects will be 
//  drawn, spawned and cleaned up, check collision, start the sounds, reset
//  everything and load the font.
// -----------------------------------------------------------------------------


class Game {
private:
    sf::RenderWindow window; 
    sf::Font font;
    Road road;
    std::unique_ptr<UserInterface> UI;

    sf::SoundBuffer startBuf;
    std::unique_ptr<sf::Sound> startSound; // we declare it as smart pointer becouse we can not construct a default buffer sound and 
    // initialite it later (if the type was only sf::Sound) AND if the sound not available it return nullptr and allow game run silently.

    sf::SoundBuffer engineBuf;
    std::unique_ptr<sf::Sound> engine;

    std::vector<std::unique_ptr<GameObject>> objects;
    PlayerCar* player; // it is a normal pointer that point to the PlayerCar class to easy access it
    // without (instead of searching in the objects variable that owns everything) owning the PlayerCar class.

    enum class State { Menu, Playing, GameOver }; // enum is used to show just the labels without storing and data or applying any methods. 
    State        state; // state will hold exactly 3 states to choose from in a single time.
    GameSettings settings;

    int   score;
    int   coins;
    float scoreAccum;
    float spawnTimer;
    float coinTimer;
    float boostSpawnTimer;
    float invincSpawnTimer;
    float scorePickupSpawnTimer;

    void loadFont();
    void handleEvents();
    void resetGame();
    void spawnEnemy();
    void spawnCoin();
    void spawnBoost();
    void spawnInvincibility();
    void spawnScorePickup();
    void checkCollisions();
    void cleanupObjects();
    void updateGame(float dt);
    void render();
    
public:
    Game();
    void run();
};
