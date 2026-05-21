#pragma once

// -----------------------------------------------------------------------------
//  Global constants  –  window size, road layout, car and truck parameters.
// -----------------------------------------------------------------------------

const int   WIN_W  = 800;  // windows width.
const int   WIN_H  = 600;  // windows height.
const float ROAD_L = 150.f;  // road left.
const float ROAD_R = 650.f;  // road right.
const int   LANES  = 4;
const float LANE_W = (ROAD_R - ROAD_L) / LANES;  // lane width.
const float CAR_W   = 44.f;  // car width.
const float CAR_H   = 80.f;  // car height.
const float TRUCK_W = CAR_W * 1.25f;  // truck width with scaling factor of 1.25
const float TRUCK_H = CAR_H * 2.8f;  // truck height with scaling factor of 2.8

