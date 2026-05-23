#pragma once
#include "game_object.h"
#include "constants.h"
#include <SFML/Graphics.hpp>


// -----------------------------------------------------------------------------
//  Invincibility – collectable that makes the player immune to crashes for 
//  few seconds. While active, a golden aura is drawn around the player car.
// -----------------------------------------------------------------------------


class Invincibility : public GameObject {
private:
    float m_x;       // is the x coordinates (at the center positioned).
    float m_y;      // is the y coordinates (at the center positioned).
    sf::Sprite sprite;

    void syncPosition();

public:
    Invincibility(float x, float y);

    void update(float dt, float scrollSpeed) override;
    void draw  (sf::RenderWindow& window) const override;
    bool isOffScreen() const override;

    bool collidesWith(float playerX, float playerY) const;

};
