// Constants.h
// Values shared by all the modules of the game (window, tree, player, axe, time...).
#pragma once

//------------------------------------------------------------
// Window
//------------------------------------------------------------
const int   WINDOW_WIDTH = 1920;
const int   WINDOW_HEIGHT = 1080;
const int   FRAME_LIMIT = 60;          // maximum frames per second

//------------------------------------------------------------
// Tree and branches
//------------------------------------------------------------
const float TREE_X = 866.f;            // left side of the trunk (centred: 866 + 188/2 = 960)
const float TREE_SCALE = 4.f;          // new_tree.png is 47 px wide
const float TREE_WIDTH = 47.f * TREE_SCALE;
const float TREE_BOTTOM = 960.f;       // ground level of the trunk
const int   NUM_BRANCHES = 6;
const float BRANCH_SPACING = 150.f;    // vertical distance between branches
const float BRANCH_HALF_WIDTH = 220.f; // new_branch.png is 440 px wide

//------------------------------------------------------------
// Player, axe, log and tombstone
//------------------------------------------------------------
const float PLAYER_SCALE = 0.17f;      // New_Player.png is 1108x1419
const float PLAYER_WIDTH = 1090.f * PLAYER_SCALE;
const float PLAYER_HEIGHT = 1401.f * PLAYER_SCALE;
const float PLAYER_GAP = 30.f;         // free space between player and trunk
const float PLAYER_Y = TREE_BOTTOM - PLAYER_HEIGHT;
const float PLAYER_LEFT_X = TREE_X - PLAYER_WIDTH - PLAYER_GAP;
const float PLAYER_RIGHT_X = TREE_X + TREE_WIDTH + PLAYER_GAP;

const float AXE_SCALE = 4.f;           // new_axe.png is 32x16
const float AXE_LEFT_X = TREE_X + 10.f - 16.f * AXE_SCALE;               // centre of the axe
const float AXE_RIGHT_X = TREE_X + TREE_WIDTH - 10.f + 16.f * AXE_SCALE; // centre of the axe
const float AXE_Y = 880.f;

const float LOG_SCALE = 4.f;           // new_log.png is 47x30
const float LOG_Y = TREE_BOTTOM - 30.f * LOG_SCALE;
const float LOG_SPEED_X = 5000.f;
const float LOG_SPEED_Y = -1500.f;

const float RIP_SCALE = 1.5f;          // new_rip.png is 140x150

//------------------------------------------------------------
// Time
//------------------------------------------------------------
const float START_TIME = 6.0f;         // seconds the player has at the beginning
const float MAX_TIME = 6.0f;           // the time bar can never be fuller than this
const float TIME_BAR_WIDTH = 400.f;
const float TIME_BAR_HEIGHT = 80.f;
