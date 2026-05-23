#include "car.h"
#include "constants.h"

// -----------------------------------------------------------------------------
//  Car  –  base vehicle class
// -----------------------------------------------------------------------------


Car::Car(const sf::Texture& tex, float x, float y, bool faceDown, float w, float h)
        : m_x(x), m_y(y), w(w), h(h), sprite(tex)
{
    auto texSize = tex.getSize();
    float srcW = static_cast<float>(texSize.x); // srcW takes the x coordinates of the sprite.
    float srcH = static_cast<float>(texSize.y); // srcW takes the y coordinates of the sprite.

    // checks if their is an image with real coordinates, 
    //then it set its origin with its scaling factor and check if I need to rotate it or not.
    if (srcW > 0.f && srcH > 0.f) { 
        sprite.setOrigin(sf::Vector2f(srcW * 0.5f, srcH * 0.5f));
        sprite.setScale(sf::Vector2f(w / srcW, h / srcH));
        if (faceDown) sprite.setRotation(sf::degrees(180.f));
    }

    syncSprite();
}

// It moves player car by the difference between of the x and y coordinates.
void Car::move(float dx, float dy) {
    m_x += dx;
    m_y += dy;
    syncSprite();
}

// It spawns player car in the x and y coordinates.
void Car::setPos(float x, float y) {
    m_x = x;
    m_y = y;
    syncSprite();
}


// The sprite origin is at its centre, so we offset y by half the vehicle height.
void Car::syncSprite() {
    sprite.setPosition(sf::Vector2f(m_x, m_y + h * 0.5f));
}

void Car::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

// return true if player car is outside the window and false if I am inside it.
bool Car::isOffScreen() const {
    bool check;
    if(m_y > WIN_H + h){
        check = true;
    }
    else{
        check = false;
    }
    return check;
}


bool Car::collidesWith(const Car& other) const {
    float ax = m_x - w * 0.5f;             // left edge of player car.
    float ay = m_y;                        // top  edge of player car. 
    float bx = other.m_x - other.w * 0.5f; // left edge of enemy car.
    float by = other.m_y;                  // top edge of enemy car.

    // It checks if all 4 conditions meet, then it returns their is a collision.
    bool check;
    if(ax < bx + other.w && ax + w > bx && ay < by + other.h && ay + h > by){
        check = true;
    }
    else{
        check = false;
    }
    return check;
}
