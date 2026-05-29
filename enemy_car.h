#pragma once
#include "car.h"

class EnemyCar : public Car {
public:
    EnemyCar(int lane, float speed);

    void update(float dt, float scrollSpeed) override;
    int  getLane()   const { return m_lane; }
    bool isCyclist() const { return m_texIdx == 2; }
    bool isMoto()    const { return m_texIdx == 3; }
    bool isTruck()   const { return m_texIdx == 4; }

private:
    int   m_lane;
    float m_speed;
    int   m_texIdx;

    EnemyCar(int lane, float speed, int texIdx);
};
