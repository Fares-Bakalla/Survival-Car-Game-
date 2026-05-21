#pragma once
#include <SFML/Graphics.hpp>

// -----------------------------------------------------------------------------
//  GameObject  –  is the abstract base class for the whole game. It is also 
//  forces any inherited class from it to write those function because they are 
//  pure virtual, and while running the game, polymorphism handles which function
//  to call. 
// -----------------------------------------------------------------------------

class GameObject {
protected:
    bool alive = true;

public:
    virtual ~GameObject() = default;

    virtual void update(float dt, float scrollSpeed) = 0; //dt variable is the change of time from the last frame and the scrollSpeed variable
                                                          // is road scrolling speed.
    virtual void draw  (sf::RenderWindow& window) const = 0;
    virtual bool isOffScreen() const = 0; 

    // It detectes the collision with any object like: other enemy cars, collectables and out of screen, then converts the bool variable to false. 
    void kill(){
        alive = false; 
    }

    // It detectes if the object is still alive or not while the window is open.
    bool isAlive() const{ 
        return alive; 
    }
    
};
