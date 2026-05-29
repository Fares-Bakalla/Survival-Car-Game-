#include "street_light.h"
#include "textures.h"
#include "constants.h"

// -----------------------------------------------------------------------------
// StreetLight  –  lamp post along the road shoulder. 
// In adition, this class is used to draw the scalled streetlight on a specific 
// position while scrolling the road.
// -----------------------------------------------------------------------------

StreetLight::StreetLight(float x, float y, bool isLeftSide)
    : m_x(x), m_y(y), isLeftSide(isLeftSide), sprite(streetlightTexture())
{
    auto  texSz = streetlightTexture().getSize();
    float texW  = static_cast<float>(texSz.x);
    float texH  = static_cast<float>(texSz.y);

    const float scale = 150.f / texH; // 150 is the reasonable scale for our window size after trying couple of numbers.
    sprite.setOrigin(sf::Vector2f(texW * 0.18f, texH)); // 0.18 is the center of the lamp after trying couple of numbers.

    if (isLeftSide) {
        sprite.setScale(sf::Vector2f( scale, scale));
    } 
    else {
        sprite.setScale(sf::Vector2f(-scale, scale)); // -scale means that the sprite will flip on the y - axis.
    }

    syncShapes(); //sets the sprite's position for the first time.
}

void StreetLight::scroll(float speed, float columnSpan) {
    m_y += speed;
    // 110 is used to not suddenly delete the streetlight from bottom the window.
    if (m_y > WIN_H + 110.f){
        m_y -= columnSpan;
    }
    syncShapes();
}

// this function will draw the streetlight above the road.
void StreetLight::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}

void StreetLight::syncShapes() {
    sprite.setPosition(sf::Vector2f(m_x, m_y));
}
