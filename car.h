#pragma once
#include "game_object.h"
#include "constants.h"
#include <SFML/Graphics.hpp>

// -----------------------------------------------------------------------------
//  Car  –  base class for every vehicle.
//  The full texture is rescaled to fill CAR_W × CAR_H on screen.
// -----------------------------------------------------------------------------



class Car : public GameObject {
private:
    void syncSprite();

protected:
    float m_x;         // x coordinate (horizontal center of the car).
    float m_y;         // y coordinate (top-edge of the car).
    float w;           // car width.
    float h;           // car height.
    sf::Sprite sprite; // the car sprite.

    void move  (float dx, float dy); // It moves the car relative to the change of displacement.
    void setPos(float  x, float  y); // It puts the car at the exact position.

public:
    // faceDown variable is used just to tell the compiler if I want the car to be rotated 180 degrees or not, and it is used only once.
    Car(const sf::Texture& tex,
        float x, float y, bool faceDown = false,
        float w = CAR_W, float h = CAR_H);

    void draw(sf::RenderWindow& window) const override;
    bool isOffScreen() const override;

    bool collidesWith(const Car& other) const; // It detect the collision between player car and the other objects.

    // Geters:
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getW() const { return w; }
    float getH() const { return h; }
};
