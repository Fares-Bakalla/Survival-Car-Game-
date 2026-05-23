#include "invincibility.h"
#include "constants.h"
#include "textures.h"
#include <algorithm>


// -----------------------------------------------------------------------------
//  Invincibility  –  shield collectable using the gold shield sprite.
// -----------------------------------------------------------------------------

Invincibility::Invincibility(float x, float y)
    : m_x(x), m_y(y), sprite(invincibilityTexture())
{
   
    auto texSize = invincibilityTexture().getSize();  // get the real x and y coordinates of the sprite.

    // The numerator is my target size that I want it and the whole fraction is how much 
    // I will shrink or expand my sprite to fit it in the game.
    float scale = (INVINC_DISPLAY_R * 3.f) / static_cast<float>(std::max(texSize.x, texSize.y));
    sprite.setOrigin(sf::Vector2f(texSize.x * 0.5f, texSize.y * 0.5f));
    sprite.setScale(sf::Vector2f(scale, scale));
    syncPosition();
}


// sets the position of the Invincibility.
void Invincibility::syncPosition() {
    sprite.setPosition(sf::Vector2f(m_x, m_y));
}

// moves the Invincibility downward on screen simulating the world scrolling toward the player.
void Invincibility::update(float dt, float scrollSpeed) {
    m_y += scrollSpeed * 60.f * dt;
    syncPosition();
}

void Invincibility::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

// return true if Invincibility is outside the window and false if it`s inside it.
bool Invincibility::isOffScreen() const {
    bool check;
    if(m_y > WIN_H + 30.f){
        check = true;
    }
    else{
        check = false;
    }
    return check;
}


// TO find the collision between the closest point from the player car to the Invincibility.
// playerX variable is the top center of the player car, while 
// playerY variable is the top edge of the player car.
bool Invincibility::collidesWith(float playerX, float playerY) const {
    float left   = playerX - CAR_W * 0.5f; // player car left side.
    float right  = playerX + CAR_W * 0.5f; // player car right side.
    float top    = playerY;                // player car top edge.
    float bottom = playerY + CAR_H;        // player car bottom edge.


    // closestX variable is the maximum x coordinate between the left side of the player car 
    // and the minimum value between the right side of the player car with the x coordinate of the Invincibility. 
    // In general, it means to find the closest x coordinate in a given range relative to the center of the Invincibility.
    // Same goes to closestY variable.
    float closestX = std::max(left,  std::min(m_x, right));
    float closestY = std::max(top,   std::min(m_y, bottom));

    // the shortest distance between the center of the Invincibility to the closestX and closestY coordiante.
    float dx = m_x - closestX;
    float dy = m_y - closestY;

    bool check;
    if ((dx * dx + dy * dy) < (INVINC_DISPLAY_R * INVINC_DISPLAY_R)){
        check = true;
    }
    else{
        check = false;
    }
    return check;
}
