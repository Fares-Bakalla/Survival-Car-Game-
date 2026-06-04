#pragma once
#include "utils.h"
#include "car.h"

// -----------------------------------------------------------------------------
//  EnemyCar  –  randomly chosen from 5 car variants that are moving toward  
//  the player car.
// -----------------------------------------------------------------------------

class EnemyCar : public Car {
private:
    int   lane;
    float speed;
    int   texIdx; // is the texture number for the enemy cars in the array of textures.

public:
    EnemyCar(int lane, float speed, int texIdx = randInt(5));

    void update(float dt, float scrollSpeed) override;
    int  getLane()   const { return lane; }
    bool isCyclist() const { return texIdx == 2; }
    bool isMoto()    const { return texIdx == 3; }
    bool isTruck()   const { return texIdx == 4; }
};
