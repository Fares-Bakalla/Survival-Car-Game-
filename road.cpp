#include "road.h"
#include "textures.h"
#include "constants.h"

// -----------------------------------------------------------------------------
//  Road  –  scrolling background + street lights 
// -----------------------------------------------------------------------------

static const float LIGHT_GAP = 180.f;  
static const int   LIGHT_AMOUNT = 6;

Road::Road() : tile(roadTexture()),tileH(0.f)
{
    auto texSize = roadTexture().getSize();
    if (texSize.x > 0 && texSize.y > 0) {
        float scale = static_cast<float>(WIN_W) / static_cast<float>(texSize.x);
        tile.setScale(sf::Vector2f(scale, scale));
        tileH = static_cast<float>(texSize.y) * scale;
    } 

    tile.setPosition(sf::Vector2f(0.f, 0.f));

    const float LEFT_EDGE  = 107.f;
    const float RIGHT_EDGE = 694.f;
    for (int i = 0; i < LIGHT_AMOUNT; ++i) {
        float y = -LIGHT_GAP + i * LIGHT_GAP;  //-180, 0, 180, ...
        lightsLeft .emplace_back(LEFT_EDGE,  y, true); //(...) is the constructor of streetlight class
        lightsRight.emplace_back(RIGHT_EDGE, y, false); // the same goes here
    }
}

// the position of the streetlight and the road while scrolling. 
void Road::scroll(float speed) {
    auto pos = tile.getPosition();
    pos.y += speed;
    if (pos.y >= tileH){
        pos.y -= tileH;
    }
    tile.setPosition(pos);

    float totalSpan = LIGHT_GAP * static_cast<float>(LIGHT_AMOUNT); // is the total number before looping again.
    for (auto& light : lightsLeft){
        light.scroll(speed, totalSpan);
    }

    for (auto& light : lightsRight){
        light.scroll(speed, totalSpan);
    }
}


void Road::draw(sf::RenderWindow& window) const {
    window.draw(tile); // it draws the road sprite once.
    sf::RenderStates above; // sf::RenderStates it is used to transform (2D transformation matrix: translate, rotate, scale) any drawn sprite
    above.transform.translate(sf::Vector2f(0.f, -tileH)); // we put the second road sprite in the negative y - axis.
    window.draw(tile, above); // it draws the road sprite above the previous one.

    for(const auto& light : lightsLeft){
        light.draw(window);
    }
    for(const auto& light : lightsRight){
        light.draw(window);
    }
}
