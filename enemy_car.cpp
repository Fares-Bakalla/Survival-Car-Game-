#include "enemy_car.h"
#include "textures.h"
#include "utils.h"
#include "constants.h"

static float enemyW(int idx) { return idx == 4 ? TRUCK_W : CAR_W; }
static float enemyH(int idx) { return idx == 4 ? TRUCK_H : CAR_H; }

EnemyCar::EnemyCar(int lane, float speed)
    : EnemyCar(lane, speed, randInt(5))
{}

EnemyCar::EnemyCar(int lane, float speed, int texIdx)
    : Car(
        enemyTexture(texIdx),
        laneCenter(lane),
        -(enemyH(texIdx)) - 10.f,
        true,
        enemyW(texIdx),
        enemyH(texIdx)
      ),
      m_lane(lane),
      m_speed(speed),
      m_texIdx(texIdx)
{}

void EnemyCar::update(float dt, float scrollSpeed) {
    move(0.f, (m_speed + scrollSpeed * 0.3f) * 60.f * dt);
}
