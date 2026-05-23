#include "textures.h"
#include <iostream>
#include <cstdlib>

// -----------------------------------------------------------------------------
//  Texture loaders.
//  Each function load the texture from  a file and if a file is not read, then it will exit.
//  Also, each function will declare a variable that stores the texture that has been loaded
//  from the file and then uses it as a sprite.
// -----------------------------------------------------------------------------

const sf::Texture& playerTexture() {
    static sf::Texture tex; 
    if (!tex.loadFromFile("sprites/player_car.png")) exit;
    return tex;
}

const sf::Texture& enemyTexture(int idx) {
    static sf::Texture textures[5];
    if (!textures[0].loadFromFile("sprites/enemy_car2.png")) exit;
    if (!textures[1].loadFromFile("sprites/enemy_car4.png")) exit;
    if (!textures[2].loadFromFile("sprites/enemy_cyclist.png")) exit;
    if (!textures[3].loadFromFile("sprites/enemy_moto.png")) exit;
    if (!textures[4].loadFromFile("sprites/enemy_truck.png")) exit;

    return textures[idx < 5 ? idx : 0];
}

const sf::Texture& roadTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/road.png")) exit;
    return tex;
}

const sf::Texture& coinTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/coin_sheet.png")) exit;
    return tex;
}

const sf::Texture& streetlightTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/streetlight.png")) exit;
    return tex;
}


const sf::Texture& speedBoostTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/speedboost.png")) exit;
    return tex;
}


const sf::Texture& invincibilityTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/invincibility.png")) exit;
    return tex;
}


const sf::Texture& scorePickupTexture() {
    static sf::Texture tex;
    if (!tex.loadFromFile("sprites/score_pickup.png")) exit;
    return tex;
}
