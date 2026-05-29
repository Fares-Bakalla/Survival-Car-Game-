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
const float TRUCK_W = CAR_W * 1.25f;  // truck width with scaling factor of 1.25.
const float TRUCK_H = CAR_H * 2.8f;  // truck height with scaling factor of 2.8.

// Coin sprite-sheet parameters with 8 frames.
const int   COIN_FRAMES     = 8;     // total frames.
const int   COIN_FRAME_W    = 65;    // pixel width of one frame.
const int   COIN_FRAME_H    = 70;    // pixel height of one frame.
const float COIN_FPS        = 12.f;  // animation speed in frames-per-second.
const float COIN_DISPLAY_R  = 18.f;  // collision + visual radius.

// Speed-boost pickup parameters
const float BOOST_DISPLAY_R      = 14.f;   // collision + visual radius.
const float BOOST_EXTRA_SPEED    =  10.f;   // speed is added on top of current speed.
const float BOOST_DURATION       =  4.f;   // seconds the boost lasts.
const float BOOST_SPAWN_INTERVAL = 9.f;   // seconds between boost-pickup spawns.

// Invincibility pickup parameters
const float INVINC_DISPLAY_R      = 14.f;  // collision + visual radius.
const float INVINC_DURATION       =  5.f;  // seconds the shield lasts.
const float INVINC_SPAWN_INTERVAL = 15.f;  // seconds between invincibility-pickup spawns.

// Score pickup parameters
const float SCORE_PICKUP_DISPLAY_R      = 14.f;   // collision + visual radius.
const int   SCORE_PICKUP_AMOUNT         = 700;    // points awarded instantly on collection.
const float SCORE_PICKUP_SPAWN_INTERVAL = 12.f;   // seconds between score-pickup spawns.

