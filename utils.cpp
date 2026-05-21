#include "utils.h"
#include "constants.h"
#include <cstdlib>

// -----------------------------------------------------------------------------
//  Helper functions to generate a random numbers and find the center of each lane.
// -----------------------------------------------------------------------------


int randInt(int upperBound) {      // upperBound variable is used for how many enemy cars I have, which is 5.
    if (upperBound <= 0) return 0; // If upperBound is 0 or negative, return 0 to prevent a crash.
    return rand() % upperBound;    // Using % upperbound keeps the result between 0 and (upperBound - 1).
}

float randFloat(float lo, float hi) { 
    // Get a random percentage between 0.0f and 1.0f, and RAND_MAX is the max number a rand() can reach.
    float t = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

    // Map that percentage to your specific [lo, hi] range.
    return lo + t * (hi - lo);
}

float laneCenter(int lane) {   // lane variable is the road that is splitted to 4 lanes.
    return ROAD_L + lane * LANE_W + LANE_W * 0.5f;
}
