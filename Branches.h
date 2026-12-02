// Branches.h
// Logic of the branches that grow on the trunk of the tree.
#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"

// Side of the tree where a branch (or the player) is
enum class Side { LEFT, RIGHT, NONE };

// Removes all the branches (used when a new game starts).
void clearBranches(Side branchPositions[]);

// Moves every branch one position down and creates a new random branch at the top.
void updateBranches(Side branchPositions[]);

// Places and flips the branch sprites according to branchPositions.
// Branches with Side::NONE are moved off-screen.
void updateBranchSprites(const Side branchPositions[], sf::Sprite branches[]);
