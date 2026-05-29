#include "enemy_car.h"
#include "textures.h"
#include "utils.h"
#include "constants.h"

// -----------------------------------------------------------------------------
//  EnemyCar  –  randomly chosen from 5 car variants that are coming in front 
//  of the player car with its position.
// -----------------------------------------------------------------------------


// the enemy width value if the index is 4 (for truck) 
// and else for the rest of the enemy cars.
static float enemyW(int idx){ 
    return idx == 4 ? TRUCK_W : CAR_W;
 }

// the enemy height value if the index is 4 (for truck) 
// and else for the rest of the enemy cars.
static float enemyH(int idx){ 
    return idx == 4 ? TRUCK_H : CAR_H; 
}

// The x coordinate of the car is one of the lanes
// and the y coordinates is when the cars are spawned in the negative y - axis.
EnemyCar::EnemyCar(int lane, float speed, int texIdx)
    :Car(enemyTexture(texIdx),laneCenter(lane),-(enemyH(texIdx)) - 10.f, true, enemyW(texIdx), enemyH(texIdx)),
      lane(lane), speed(speed), texIdx(texIdx) {}


// scrollspeed is the global road scroll speed, which means how fast the background is scrolling.
// In addition, the y coordinate = the enemy speed + 30% of the player car speed which is (scrollspeed too), 
// and this 30% is to simulate the real world because when I move fast not all the cars around me move fast too.
void EnemyCar::update(float dt, float scrollSpeed) {
    move(0.f, (speed + scrollSpeed * 0.3f) * 60.f * dt);
}
