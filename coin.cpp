#include "coin.h"
#include "textures.h"
#include "utils.h"
#include "constants.h"
#include <algorithm>

// -----------------------------------------------------------------------------
//  Coin  –  animated sprite-sheet collectible.
//
//  The code below follows the same pattern shown:
//    1. Build a std::vector<sf::IntRect> with one rect per animation frame.
//    2. Use a sf::Clock to measure how long the current frame has been shown.
//    3. When elapsed, it advances to the next frame 
//       and call setTextureRect(m_frames[m_currFrame]). 
// -----------------------------------------------------------------------------

Coin::Coin(float x, float y)
    : m_x(x), m_y(y), currFrame(randInt(COIN_FRAMES)), sprite(coinTexture())
{
    // Build the frame list, which for each entry has a 65×70 slice of the sprite. 
    // Also, frame i is located at x = i * COIN_FRAME_W and y = 0 coordinates.
    for (int i = 0; i < COIN_FRAMES; ++i) {
        frames.push_back(sf::IntRect(sf::Vector2i(i * COIN_FRAME_W, 0), sf::Vector2i(COIN_FRAME_W, COIN_FRAME_H)));
    }

    sprite.setOrigin(sf::Vector2f(COIN_FRAME_W * 0.5f, COIN_FRAME_H * 0.5f));

    // The numerator is my target size that I want it and the whole fraction is how much 
    // I will shrink or expand my sprite to fit it in the game.
    const float scale = (COIN_DISPLAY_R * 2.f) / static_cast<float>(std::max(COIN_FRAME_W, COIN_FRAME_H));
    sprite.setScale(sf::Vector2f(scale, scale));

    sprite.setTextureRect(frames[currFrame]); // each frame is choosen randomly.
    syncPosition();                           // sets the position of the coin.
}

// moves the coin downward on screen simulating the world scrolling toward the player while animating it.
void Coin::update(float dt, float scrollSpeed) {
    m_y += scrollSpeed * 60.f * dt;

    const float frameMs = 1000.f / COIN_FPS;       // the visibility of each frame in ms.
    if (clock.getElapsedTime().asMilliseconds() >= frameMs) {
        currFrame++;
        if (currFrame >= static_cast<int>(frames.size())){
            currFrame = 0;
        }
        clock.restart();
        sprite.setTextureRect(frames[currFrame]);
    }

    syncPosition();
}

// sets the position of the coin.
void Coin::syncPosition() {
    sprite.setPosition(sf::Vector2f(m_x, m_y));
}

void Coin::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

// return true if coin is outside the window and false if it`s inside it.
bool Coin::isOffScreen() const {
    bool check;
    if(m_y > WIN_H + 30.f){
        check = true;
    }
    else{
        check = false;
    }
     return check;
}

// TO find the collision between the closest point from the player car to the coin.
// playerX variable is the top center of the player car, while 
// playerY variable is the top edge of the player car.
bool Coin::collidesWith(float playerX, float playerY) const {
    float left   = playerX - CAR_W * 0.5f; // player car left side.
    float right  = playerX + CAR_W * 0.5f; // player car right side.
    float top    = playerY;                // player car top edge.
    float bottom = playerY + CAR_H;        // player car bottom edge.

    // closestX variable is the maximum x coordinate between the left side of the player car 
    // and the minimum value between the right side of the player car with the x coordinate of the coin. 
    // In general, it means to find the closest x coordinate in a given range relative to the center of the coin.
    // Same goes to closestY variable.
    float closestX = std::max(left,  std::min(m_x, right));
    float closestY = std::max(top,   std::min(m_y, bottom));

    // the shortest distance between the center of the coin to the closestX and closestY coordiante.
    float dx = m_x - closestX;
    float dy = m_y - closestY;

    bool check;
    if((dx * dx + dy * dy) < (COIN_DISPLAY_R * COIN_DISPLAY_R)){
        check = true;
    }
    else{
        check = false;
    }
    return check;
}
