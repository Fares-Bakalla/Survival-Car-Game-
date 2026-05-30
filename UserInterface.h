#pragma once
#include "constants.h"
#include <SFML/Graphics.hpp>
#include <string>

// -----------------------------------------------------------------------------
//  UserInterface  –  score display, menus, game-over screen.
// -----------------------------------------------------------------------------

class UserInterface {
private:
    sf::Text scoreTxt;
    sf::Text coinsTxt;

    sf::Text titleTxt; 
    sf::Text promptTxt; // the sentence "Press ENTER to start" and "Press ENTER for Menu".
    sf::Text controlsTxt;
    sf::Text diffTxt;

    sf::Text gameOverTxt;
    sf::Text finalStatsTxt;

    void centerText (sf::Text& text, float y);
    void drawOverlay(sf::RenderWindow& window, int alpha); 

public:

    // Without explicit, C++ treats single-argument constructors as implicit conversion rules. 
    // That means the compiler is allowed to silently construct a UserInterface from a 
    // sf::Font whenever it needs to.  
    explicit UserInterface(sf::Font& font);

    void update      (int score, int coins);
    void drawPlaying (sf::RenderWindow& window); 
    void drawMenu    (sf::RenderWindow& window, const std::string& difficulty);
    void drawGameOver(sf::RenderWindow& window, int score, int coins);
};
