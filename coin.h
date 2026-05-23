#pragma once
#include "game_object.h"
#include "constants.h"
#include <SFML/Graphics.hpp>
#include <vector>

// -----------------------------------------------------------------------------
//  Coin  –  gold collectable with an animation. The animation uses an sf::Clock + 
//  std::vector<sf::IntRect>, cycling frames at COIN_FPS frames per second.
// -----------------------------------------------------------------------------

class Coin : public GameObject {
private:
    float m_x;   // is the x coordinates (at the center positioned).
    float m_y;   // is the y coordinates (at the center positioned).

    std::vector<sf::IntRect> frames; // all the 8 frames.
    int currFrame;                   // the number current frame that will be drawn.
    sf::Clock clock;
    sf::Sprite sprite;

    void syncPosition();

public:
    Coin(float x, float y);

    void update(float dt, float scrollSpeed) override;
    void draw  (sf::RenderWindow& window) const override;
    bool isOffScreen() const override;

    bool collidesWith(float playerX, float playerY) const;
};
