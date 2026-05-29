#pragma once
#include <SFML/Graphics.hpp>

// -----------------------------------------------------------------------------
//  StreetLight  –  lamp post along the road shoulder.
// -----------------------------------------------------------------------------

class StreetLight {
private:
    float m_x;
    float m_y;
    bool  isLeftSide;
    sf::Sprite sprite;

    void syncShapes();

public:
    StreetLight(float x, float y, bool isLeftSide);
    void scroll(float speed, float columnSpan);
    void draw  (sf::RenderWindow& window) const;
};
