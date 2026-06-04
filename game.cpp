#include "game.h"
#include <ctime>
#include <cstdint>
#include <algorithm>
#include <iostream>

// -----------------------------------------------------------------------------
//  Game  –  Supervisor class of all the game.
// -----------------------------------------------------------------------------


// In the constructor, 1) we upload the FONT and the SOUNDS, 2) we declare the window and its framslimit,
// 3) we declare the state of the game (it shows the Menu with Easy difficulity) and finally give initialize all variables equal 0.
Game::Game()
    : window(sf::VideoMode(sf::Vector2u(WIN_W, WIN_H)), "SURVIVAL CAR GAME"), state(State::Menu), settings(GameSettings::easy()),
      score(0), coins(0), scoreAccum(0.f), spawnTimer(0.f), coinTimer(0.f), boostSpawnTimer(0.f), invincSpawnTimer(0.f), 
      scorePickupSpawnTimer(0.f), player(nullptr)
{
    window.setFramerateLimit(60); // it controls how many fps the window render else it will run according to the CPU speed.
    srand(time(nullptr)); 

    loadFont();
    UI = std::make_unique<UserInterface>(font);

    bool startOk = startBuf.loadFromFile("sounds/start_engine.wav");
    if (startOk) {
        startSound = std::make_unique<sf::Sound>(startBuf);
        startSound->setLooping(false);
        startSound->setVolume(80.f);
    } else {
        std::cout << "start_engine sound was not found.\n";
    }

    bool audioOk = engineBuf.loadFromFile("sounds/the_rest.wav");
    if (audioOk) {
        engine = std::make_unique<sf::Sound>(engineBuf);
        engine->setLooping(true);
        engine->setVolume(60.f);
    } else {
        std::cout << "the_rest.wav sound was not found.\n";
    }
}


void Game::loadFont() {
   if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        std::cout << "ERROR: could not load any font!\n";
    }
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) { 
        float dt = clock.restart().asSeconds();
        // it caps down each frame when a frame takes too long, no matter how slow the machine gets, the simulation never advances more than 50ms in one step.
        if (dt > 0.05f){
            dt = 0.05f;
        }

        // To handle the main Events (X, Escap, Enter and the number of difficulties).
        handleEvents(); 
        if (state == State::Playing){
            updateGame(dt);
        }

        render();
    }
}

void Game::handleEvents() {
    // the pollEvent() it returns a std::optional<sf::Event>. So, the event-> doesn`t mean 
    // that it is a pointer, NO, it mean optional`s -> operator which basically mimics the behaviour of the 
    // pointer, and also to get direclty access to the event not checking if it is pressed or not then return the event. 
    while (auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }             

        // While here, key is a pointer becasue it will point to a specific keyPressed from the keyboard and
        // keyPressed struct has 5 build in variables: sf::Keyboard::Key code ; bool of alt, control, shift or system, either WIN OR CMD.
        if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                window.close();
            }

            if (state != State::Playing) {
                if (key->code == sf::Keyboard::Key::Num1) settings = GameSettings::easy();
                if (key->code == sf::Keyboard::Key::Num2) settings = GameSettings::normal();
                if (key->code == sf::Keyboard::Key::Num3) settings = GameSettings::hard();
            }

            if (key->code == sf::Keyboard::Key::Enter) {
                if(state == State::Menu){
                    resetGame();
                }
                else if (state == State::GameOver){
                    state = State::Menu;
                }
            }
        }
    }
}

// it runs every time the player starts a new game. 
// it clear all variables and objects, also it create the player car, fnally start the sound.
void Game::resetGame() {
    objects.clear();

    auto playerPtr = std::make_unique<PlayerCar>(laneCenter(1), static_cast<float>(WIN_H) - CAR_H - 40.f,
    settings.startMaxSpeed);
    player = playerPtr.get();
    objects.push_back(std::move(playerPtr));

    score      = 0;
    coins      = 0;
    scoreAccum = 0.f;
    spawnTimer = 0.f;
    coinTimer  = 0.f;
    boostSpawnTimer       = 0.f;
    invincSpawnTimer      = 0.f;
    scorePickupSpawnTimer = 0.f;
    state = State::Playing;

    if(engine){
        engine->stop();
    }

    if(startSound){
        startSound->play();
    }
}

// It tries to spawn a new enemy car in a random lane, but first checks if that lane is already "blocked" near the top of the screen.
void Game::spawnEnemy() {
    int lane = randInt(LANES);
    // before spawn new enemy car, we have to check if there is an already available enemy car in the same lane
    // and to see if the enemy->getY() is less than the height of the car(100, because car height is 80 so we add 20 just to let a bit of space)
    // because it will be too close to where the new car would appear. 
    for (const auto& obj : objects) {
        if (auto* enemy = dynamic_cast<EnemyCar*>(obj.get())) {
            if (enemy->getLane() == lane && enemy->getY() < 100.f){
                return;
            }
        }
    }

    // It gives the enemy a random speed between a minimum and maximum, so not all enemies move at the same pace.
    float speed = 3.f + randFloat(0.f, 2.2f);
    objects.push_back(std::make_unique<EnemyCar>(lane, speed));
}

void Game::spawnCoin() {
    float cx = randFloat(ROAD_L + 20.f, ROAD_R - 20.f);
    objects.push_back(std::make_unique<Coin>(cx, -20.f));
}

void Game::spawnBoost() {
    float bx = randFloat(ROAD_L + 30.f, ROAD_R - 30.f);
    objects.push_back(std::make_unique<SpeedBoost>(bx, -20.f));
}

void Game::spawnInvincibility() {
    float ix = randFloat(ROAD_L + 30.f, ROAD_R - 30.f);
    objects.push_back(std::make_unique<Invincibility>(ix, -20.f));
}

void Game::spawnScorePickup() {
    float sx = randFloat(ROAD_L + 30.f, ROAD_R - 30.f);
    objects.push_back(std::make_unique<ScorePickup>(sx, -20.f));
}

// AABB helper used by the compound hitboxes below.
static bool rectOverlap(float ax, float ay, float aw, float ah,
                        float bx, float by, float bw, float bh) {
    return ax < bx + bw && ax + aw > bx
        && ay < by + bh && ay + ah > by;
}

static bool cyclistCollides(const Car& cyclist, const Car& player) {
    float cx = cyclist.getX() - CAR_W * 0.5f;
    float cy = cyclist.getY();
    float px = player.getX() - CAR_W * 0.5f;
    float py = player.getY();

    bool body = rectOverlap(cx + CAR_W * 0.28f, cy + CAR_H * 0.20f,
                            CAR_W * 0.44f,      CAR_H * 0.80f,
                            px, py, CAR_W, CAR_H);
    bool handlebar = rectOverlap(cx + CAR_W * 0.04f, cy + CAR_H * 0.64f,
                                 CAR_W * 0.92f,      CAR_H * 0.20f,
                                 px, py, CAR_W, CAR_H);
    return body || handlebar;
}

static bool motoCollides(const Car& moto, const Car& player) {
    float cx = moto.getX() - CAR_W * 0.5f;
    float cy = moto.getY();
    float px = player.getX() - CAR_W * 0.5f;
    float py = player.getY();

    bool body = rectOverlap(cx + CAR_W * 0.32f, cy + CAR_H * 0.10f,
                            CAR_W * 0.36f,      CAR_H * 0.90f,
                            px, py, CAR_W, CAR_H);
    bool handlebar = rectOverlap(cx + CAR_W * 0.08f, cy + CAR_H * 0.75f,
                                 CAR_W * 0.84f,      CAR_H * 0.17f,
                                 px, py, CAR_W, CAR_H);
    return body || handlebar;
}

// to check if there is a collision with: enemy, boost, coin, invinsibility, score pickup.
void Game::checkCollisions() {
    for (auto& obj : objects) {
        if (obj.get() == player) continue;

        if (auto* coin = dynamic_cast<Coin*>(obj.get())) {
            if (coin->isAlive() && coin->collidesWith(player->getX(), player->getY())) {
                coin->kill();
                coins += 1;
            }
        }
        else if (auto* boost = dynamic_cast<SpeedBoost*>(obj.get())) {
            if (boost->isAlive() && boost->collidesWith(player->getX(), player->getY())) {
                boost->kill();
                player->applySpeedBoost(BOOST_EXTRA_SPEED, BOOST_DURATION);
            }
        }
        else if (auto* sp = dynamic_cast<ScorePickup*>(obj.get())) {
            if (sp->isAlive() && sp->collidesWith(player->getX(), player->getY())) {
                sp->kill();
                score += SCORE_PICKUP_AMOUNT;
            }
        }
        else if (auto* invinc = dynamic_cast<Invincibility*>(obj.get())) {
            if (invinc->isAlive() && invinc->collidesWith(player->getX(), player->getY())) {
                invinc->kill();
                player->applyInvincibility(INVINC_DURATION);
            }
        }
        else if (auto* enemy = dynamic_cast<EnemyCar*>(obj.get())) {
            bool hit;
            if (enemy->isCyclist()){
                hit = cyclistCollides(*enemy, *player);
            }
            else if (enemy->isMoto()){
                hit = motoCollides(*enemy, *player);
            }
            else{
                hit = player->collidesWith(*enemy);
            }
            
            // we check if the player invinsible or not.
            if (!player->isInvincible() && hit) {
                state = State::GameOver;
                if(engine){
                    engine->stop();
                }
                if(startSound){
                    startSound->stop();
                }
            }
        }
    }
}

// It removes dead or off-screen objects from the objects vector every frame, keeping only what should still exist.
// It clean up the dead object from the memory.
void Game::cleanupObjects() {
    std::vector<std::unique_ptr<GameObject>> survivors;

    // A vector internally uses a regular array. When that array is full and you add one more item, the vector: Allocates a bigger array, 
    // Copies everything over and Deletes the old array. With reserve(N), it says: 
    // "I know I'll add up to N items, allocate enough space now" — so the loop runs without any reallocation.
    survivors.reserve(objects.size());

    for (auto& obj : objects) {
        bool isPlayer ;
        if(obj.get() == player){
            isPlayer = true;
        }
        else{
            isPlayer= false;
        }
        bool stillLive = obj->isAlive() && !obj->isOffScreen();
        if (isPlayer || stillLive)
            survivors.push_back(std::move(obj));
    }

    objects = std::move(survivors);
}

// While playing... 1)play the engine sound 2) Spawn the objects AND ramup the speed of player while scrolling.
// 3) It check the collision with other object. 4) It clean up the dead object from the memory.
void Game::updateGame(float dt) {
    if (startSound->getStatus() != sf::Sound::Status::Playing  &&
        engine->getStatus()     != sf::Sound::Status::Playing) {
        engine->play();
    }

    float scrollSpeed = player->getSpeed();
    road.scroll(scrollSpeed);

    
    // the whole thing runs on a timer, not every frame. Without that timer, you'd get hundreds of enemies per second.
    spawnTimer += dt;
    if (spawnTimer >= settings.enemySpawnInterval) {
        spawnTimer = 0.f;
        spawnEnemy();
    }

    coinTimer += dt;
    if (coinTimer >= settings.coinSpawnInterval) {
        coinTimer = 0.f;
        spawnCoin();
    }

    boostSpawnTimer += dt;
    if (boostSpawnTimer >= BOOST_SPAWN_INTERVAL) {
        boostSpawnTimer = 0.f;
        spawnBoost();
    }

    invincSpawnTimer += dt;
    if (invincSpawnTimer >= INVINC_SPAWN_INTERVAL) {
        invincSpawnTimer = 0.f;
        spawnInvincibility();
    }

    scorePickupSpawnTimer += dt;
    if (scorePickupSpawnTimer >= SCORE_PICKUP_SPAWN_INTERVAL) {
        scorePickupSpawnTimer = 0.f;
        spawnScorePickup();
    }

    player->rampUp();
    for (auto& obj : objects){
        obj->update(dt, scrollSpeed);
    }

    checkCollisions();
    cleanupObjects();

    float difficultyMul = settings.startMaxSpeed / 9.f; // just scales how fast for example the bucket fills based on difficulty, hard = fills faster = score grows faster.

    // It calculates how much for example to pour into the bucket each frame.
    scoreAccum += scrollSpeed * difficultyMul * dt * 2.f; // if I removed the constant 2 it means the bucket will just fills slower, so instead of getting 1 point every ~6 frames you'd get 1 point every ~12 frames.
    while (scoreAccum >= 1.f) { 
        score++; 
        scoreAccum -= 1.f; 
    }

    UI->update(score, coins);
}

// This function display the road, all objects, the shield and the score and coin while playing.
void Game::render() {
    window.clear();
    road.draw(window);

    if (state != State::Menu) { // I want all the objects to be drawn while playing and when I die (GAMEOVER).
        for (const auto& obj : objects)
            if (dynamic_cast<const Coin*>(obj.get())           ||
                dynamic_cast<const SpeedBoost*>(obj.get())     ||
                dynamic_cast<const Invincibility*>(obj.get())  ||
                dynamic_cast<const ScorePickup*>(obj.get())){
                    obj->draw(window);
                }

        for(const auto& obj : objects) 
            if(dynamic_cast<const EnemyCar*>(obj.get())   || 
               dynamic_cast<const PlayerCar*>(obj.get())){
                    obj->draw(window);
               }

        if (player->isInvincible()) {
            const float auraR = CAR_W * 0.85f;
            sf::CircleShape aura(auraR); // sf::CircleShape takes as the variable argument the radius of the circle.
            aura.setOrigin(sf::Vector2f(auraR, auraR));
            aura.setFillColor   (sf::Color(255, 215, 0,  55));
            aura.setOutlineThickness(3.f);
            aura.setOutlineColor(sf::Color(255, 215, 0, 200));
            aura.setPosition(sf::Vector2f(player->getX(), player->getY() + CAR_H * 0.5f));
            window.draw(aura);
        }

        UI->drawPlaying(window);
    }

    if (state == State::Menu){
        UI->drawMenu(window, settings.label);
    }
    if (state == State::GameOver){
        UI->drawGameOver(window, score, coins);
    }

    window.display();
}
