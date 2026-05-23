#pragma once
#include <SFML/Graphics.hpp>


// -----------------------------------------------------------------------------
//  This header is used to load the texture into a sprite.
// -----------------------------------------------------------------------------


const sf::Texture& playerTexture();  // player car.
const sf::Texture& enemyTexture(int idx); // The idx variable is the number of enemie`s sprites: 2 cars, 1 cyclist, 1 motorbike and 1 truck.
const sf::Texture& roadTexture(); // Scrolling background.
const sf::Texture& coinTexture(); // Animated coin sprite-sheet.
const sf::Texture& streetlightTexture(); // Lamp-post sprite.
const sf::Texture& speedBoostTexture(); // speed_boost sprite.
const sf::Texture& invincibilityTexture(); // Invincibility sprite.
const sf::Texture& scorePickupTexture(); // score_pickup sprite.

