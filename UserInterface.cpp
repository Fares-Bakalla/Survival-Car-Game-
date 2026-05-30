#include "UserInterface.h"
#include <cstdint>
#include <string>

// -----------------------------------------------------------------------------
//  UserInterface  –  score display, menus, game-over screen.
// -----------------------------------------------------------------------------

// sf::Text arguments take(font, string, size).
UserInterface::UserInterface(sf::Font& font)
    : scoreTxt    (font, "",              22),
      coinsTxt    (font, "",              18),
      titleTxt    (font, "SURVIVAL CAR GAME",   54),
      promptTxt   (font, "",              24),
      controlsTxt (font, "WASD / Arrows: drive   |   1-2-3: difficulty", 16),
      diffTxt     (font, "",              22),
      gameOverTxt (font, "GAME OVER",     52),
      finalStatsTxt(font, "",             28)
{
    scoreTxt.setFillColor(sf::Color::White);
    scoreTxt.setPosition(sf::Vector2f(10.f, 10.f));

    coinsTxt.setFillColor(sf::Color(255, 215, 0));
    coinsTxt.setPosition(sf::Vector2f(10.f, 38.f));

    titleTxt.setFillColor(sf::Color(220, 30, 30));
    titleTxt.setOutlineThickness(3.f);
    titleTxt.setOutlineColor(sf::Color(80, 0, 0));

    promptTxt.setFillColor(sf::Color::White);
    controlsTxt.setFillColor(sf::Color(190, 190, 190));
    diffTxt.setFillColor(sf::Color::Cyan);

    gameOverTxt.setFillColor(sf::Color::Red);
    gameOverTxt.setOutlineThickness(2.f);
    gameOverTxt.setOutlineColor(sf::Color(80, 0, 0));

    finalStatsTxt.setFillColor(sf::Color::White);
}

// update the value of score and coin that you`ve collected and gained.
void UserInterface::update(int score, int coins) {
    scoreTxt.setString("Score:  " + std::to_string(score));
    coinsTxt.setString("Coins:  " + std::to_string(coins));
}

// this is shown while playing the game at the top left corner.
void UserInterface::drawPlaying(sf::RenderWindow& window) {
    window.draw(scoreTxt);
    window.draw(coinsTxt);
}

void UserInterface::drawMenu(sf::RenderWindow& window, const std::string& difficulty) {
    drawOverlay(window, 150);     // here a light gray rectangle is drawn on the window.
    centerText(titleTxt, WIN_H * 0.5f - 130.f); 
    window.draw(titleTxt);

    diffTxt.setString("Difficulty: " + difficulty);
    centerText(diffTxt, WIN_H * 0.5f - 50.f);   
    window.draw(diffTxt);

    promptTxt.setString("Press ENTER to Start");
    promptTxt.setFillColor(sf::Color::White);
    centerText(promptTxt, WIN_H * 0.5f);          
    window.draw(promptTxt);

    centerText(controlsTxt, WIN_H * 0.5f + 52.f); 
    window.draw(controlsTxt);
}

void UserInterface::drawGameOver(sf::RenderWindow& window, int score, int coins) {
    drawOverlay(window, 185);

    centerText(gameOverTxt, WIN_H * 0.5f - 120.f);
    window.draw(gameOverTxt);

    finalStatsTxt.setString("Final Score: " + std::to_string(score));
    finalStatsTxt.setFillColor(sf::Color::White);
    centerText(finalStatsTxt, WIN_H * 0.5f - 40.f);
    window.draw(finalStatsTxt);

    finalStatsTxt.setString("Coins Collected: " + std::to_string(coins));
    finalStatsTxt.setFillColor(sf::Color(255, 215, 0));
    centerText(finalStatsTxt, WIN_H * 0.5f + 5.f);
    window.draw(finalStatsTxt);

    promptTxt.setString("Press ENTER for Menu");
    promptTxt.setFillColor(sf::Color::Yellow);
    centerText(promptTxt, WIN_H * 0.5f + 62.f);
    window.draw(promptTxt);
}

void UserInterface::centerText(sf::Text& text, float y) {
    auto bounds = text.getGlobalBounds(); // bounds will return an sf::FloatRect(size.x // width, size.y // height) and 
    // getGlobalBounds() is used at runtime after finishing all the edits of the text is called then 
    // it measures the actual rendered rectangle that wraps around the text on screen.
    
    text.setPosition(sf::Vector2f(WIN_W * 0.5f - bounds.size.x * 0.5f, y));
}

// it draws the rectangle in both (GAME OVER screen and the MENU) which is my window dimension with alpha transparency. 
void UserInterface::drawOverlay(sf::RenderWindow& window, int alpha) {
    sf::RectangleShape dim(sf::Vector2f(static_cast<float>(WIN_W), static_cast<float>(WIN_H)));
    dim.setFillColor(sf::Color(0, 0, 0, static_cast<uint8_t>(alpha))); //how transparent the black is (0 = fully invisible, 255 = fully opaque)
    window.draw(dim);
}
