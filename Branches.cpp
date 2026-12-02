// Branches.cpp
#include "Branches.h"
#include <cstdlib>

/// <summary>
/// Sets every position of the array to Side::NONE.
/// </summary>
void clearBranches(Side branchPositions[]) {
	for (int i = 0; i < NUM_BRANCHES; i++)
		branchPositions[i] = Side::NONE;
}

/// <summary>
/// Creates a new branch position at the top of the tree and moves all the other
/// branches down one position. The new position is randomly left (20 %),
/// right (20 %) or none (60 %).
/// The random generator is seeded only once, at the start of main().
/// </summary>
/// <param name="branchPositions">array of branch sides (left, right, none)</param>
void updateBranches(Side branchPositions[]) {
	// Move all the branches down one place
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
		branchPositions[j] = branchPositions[j - 1];

	// Spawn a new branch at position 0
	int r = rand() % 5;
	switch (r) {
	case 0:
		branchPositions[0] = Side::LEFT;
		break;
	case 1:
		branchPositions[0] = Side::RIGHT;
		break;
	default:
		branchPositions[0] = Side::NONE;
		break;
	}
}

/// <summary>
/// Prepares the branch sprites for rendering from the current branch positions.
/// A left branch is mirrored and placed on the left of the trunk, a right branch is
/// placed on the right, and a branch with no side is moved off-screen.
/// </summary>
/// <param name="branchPositions">array of branch sides (left, right, none)</param>
/// <param name="branches">array of branch sprites</param>
void updateBranchSprites(const Side branchPositions[], sf::Sprite branches[]) {
	const float leftCentreX = TREE_X + 10.f - BRANCH_HALF_WIDTH;
	const float rightCentreX = TREE_X + TREE_WIDTH - 10.f + BRANCH_HALF_WIDTH;

	for (int i = 0; i < NUM_BRANCHES; i++) {
		float height = i * BRANCH_SPACING + 40.f;   // 40 = half of the image height
		if (branchPositions[i] == Side::LEFT) {
			branches[i].setPosition({ leftCentreX, height });
			branches[i].setScale({ -1.f, 1.f });    // mirror: the leaves point to the left
		}
		else if (branchPositions[i] == Side::RIGHT) {
			branches[i].setPosition({ rightCentreX, height });
			branches[i].setScale({ 1.f, 1.f });
		}
		else {
			branches[i].setPosition({ 3000.f, height });
		}
	}
}
