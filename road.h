#pragma once
#include "street_light.h"
#include <SFML/Graphics.hpp>
#include <vector>

// -----------------------------------------------------------------------------
//  Road  –  scrolling background + street lights 
// -----------------------------------------------------------------------------

class Road {
private:
    sf::Sprite tile;  // The road sprite.
    float tileH;      // The hight of tile (road) in pixels.
    std::vector<StreetLight> lightsLeft;
    std::vector<StreetLight> lightsRight;

public:
    Road();

    void scroll(float speed);
    void draw  (sf::RenderWindow& window) const;
};
