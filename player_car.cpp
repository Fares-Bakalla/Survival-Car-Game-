#include "player_car.h"
#include "textures.h"
#include "constants.h"
#include <SFML/Window.hpp>
#include <algorithm> 

// -----------------------------------------------------------------------------
//  PlayerCar  –  F1 car controlled by WASD / arrow keys
// -----------------------------------------------------------------------------


// If maxspeed parameter is declared in .h file as a constant value, then in .cpp file 
// we need to use this parameter otherwise it will be ignored so I can`t do like this: maxspeed(9.f) WRONG.
PlayerCar::PlayerCar(float x, float y, float maxSpeed)
    : Car(playerTexture(), x, y, false), speed(4.f), maxSpeed(maxSpeed), boostTimer(0.f), boostAmount(0.f), invincTimer(0.f){}


// It is used to increase the speed whether you ate the speed boost or not.
void PlayerCar::rampUp() {

    // When W button is pushed, it increases 3 units on top of any active speed boost.
    // if I ate the speed boost then my effectiveMax = 12 + 10 + 3. Otherwise, = 12 + 0 + 3.
    float effectiveMax = maxSpeed + (boostTimer > 0.f ? boostAmount : 0.f) + 3.f;

    // To clamps the speed to effectiveMax because the speed is increased by the time dt.
    if (speed > effectiveMax) speed = effectiveMax;   
}


// It clamps the speed in a specific value, to control the movement of the car
// and to control the boost and invinc Timers.
void PlayerCar::update(float dt, float /*scrollSpeed*/) {
    const float steerSpeed = 300.f;     // player speed when go right or left.
    const float gasAccel   =   4.0f;
    const float brakeDecel =   6.0f;

    float dx = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        dx = -steerSpeed * dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        dx =  steerSpeed * dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        speed += gasAccel * dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        speed -= brakeDecel * dt;

    if (boostTimer > 0.f) {
        boostTimer -= dt;   // reduce the boostTimer by dt
        if (boostTimer <= 0.f) {
            boostTimer  = 0.f;
            boostAmount = 0.f;
        }
    }

    bool wPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
                    sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);

    float SpeedWithoutW = maxSpeed + (boostTimer > 0.f ? boostAmount : 0.f);
    float SpeedWithW  = SpeedWithoutW + 3.f; // W can push 3 units beyond the efectiveMax

    if (!wPressed && speed > SpeedWithoutW)
        speed -= 4.f * dt; // decay back toward SpeedWithoutW when W is released

    speed = std::max(0.f, std::min(speed, wPressed ? SpeedWithW : SpeedWithoutW)); //To clamp the speed.

    if (invincTimer > 0.f) {
        invincTimer -= dt;  // reduce the invincTimer by dt
        if (invincTimer <= 0.f) invincTimer = 0.f;
    }

    move(dx, 0.f);
    keepOnRoad();
}

// To put the car in the road frame not exceeding it.
void PlayerCar::keepOnRoad() {

    // keeping the car on the left horizontal distance.
    if (m_x - CAR_W * 0.5f < ROAD_L){
        m_x = ROAD_L + CAR_W * 0.5f;
    }

    // keeping the car on the right horizontal distance.
    if (m_x + CAR_W * 0.5f > ROAD_R){
        m_x = ROAD_R - CAR_W * 0.5f;
    }

    // keeping the car on the top vertical distance.
    if (m_y < 0.f){
        m_y = 0.f;
    }

    // keeping the car on the bottom vertical distance.
    if (m_y + CAR_H > WIN_H){
        m_y = static_cast<float>(WIN_H) - CAR_H;
    }

    setPos(m_x, m_y);
}

// increase the speed with a given extraSpeedvalue for a given duration.
void PlayerCar::applySpeedBoost(float extraSpeed, float duration) {
    boostAmount = extraSpeed;
    boostTimer  = duration;
    speed = maxSpeed + boostAmount;
}

// the duration for the car to be immune against the enemy cars.
void PlayerCar::applyInvincibility(float duration) {
    invincTimer = duration;
}
