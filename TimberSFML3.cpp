/// <summary>
/// Timber!!!: the player chops the tree while switching between left and right.
/// Each chop increases the score and adds a little time. The player must avoid
/// the branches on his current side. The game ends if a branch hits the player
/// or if the time runs out.
/// </summary>

// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

// Modules of the game
#include "Constants.h"
#include "NPC.h"
#include "Branches.h"
#include "HUD.h"

// Make code easier to type with "using namespace"
using namespace sf;

const int NUM_NPC = 4;   // 1 bee + 3 clouds

//============================================================
// AUXILIARY FUNCTIONS
//============================================================

/// <summary>
/// Loads a texture from a file. If the file is missing it prints a clear error
/// message instead of silently drawing a white square.
/// </summary>
static bool loadTexture(Texture& texture, const std::string& path)
{
	if (!texture.loadFromFile(path)) {
		std::cerr << "ERROR: cannot load the image " << path << std::endl;
		return false;
	}
	return true;
}

/// <summary>
/// Loads a sound buffer from a file and reports an error if it fails.
/// </summary>
static bool loadSound(SoundBuffer& buffer, const std::string& path)
{
	if (!buffer.loadFromFile(path)) {
		std::cerr << "ERROR: cannot load the sound " << path << std::endl;
		return false;
	}
	return true;
}

//============================================================
// GAME
//============================================================
int main()
{
	// Seed the random generator ONCE (branches, clouds and bee use rand())
	srand(static_cast<unsigned int>(time(nullptr)));

	// Create a video mode object
	VideoMode vm({ WINDOW_WIDTH, WINDOW_HEIGHT });

	// Create and open a window for the game
	RenderWindow window(vm, "Timber!!!", sf::State::Windowed);
	window.setFramerateLimit(FRAME_LIMIT);

	//--------------------------------------------------------
	//  TEXTURES AND SPRITES
	//--------------------------------------------------------
	// Background: the image is 700x500, so it is scaled to cover the 1920x1080 window
	Texture textureBackground;
	loadTexture(textureBackground, "graphics/new_background.png");
	Sprite spriteBackground(textureBackground);
	spriteBackground.setPosition({ 0, 0 });
	spriteBackground.setScale({ 3, 2.25 });

	// Tree
	Texture textureTree;
	loadTexture(textureTree, "graphics/new_tree.png");
	Sprite spriteTree(textureTree);
	spriteTree.setPosition({ TREE_X, 0 });
	spriteTree.setScale({ TREE_SCALE, TREE_SCALE });

	// RIP sprite (it is shown beside the tree when the player is squished)
	Texture textureRIP;
	loadTexture(textureRIP, "graphics/new_rip.png");
	Sprite spriteRIP(textureRIP);
	spriteRIP.setScale({ RIP_SCALE, RIP_SCALE });

	// Player (the picture is very big, so it is shrunk and smoothed)
	Texture texturePlayer;
	loadTexture(texturePlayer, "graphics/New_Player.png");
	texturePlayer.setSmooth(true);
	Sprite spritePlayer(texturePlayer);
	spritePlayer.setScale({ PLAYER_SCALE, PLAYER_SCALE });

	// Axe: its origin is its centre so it can be mirrored (scale.x = -1)
	Texture textureAxe;
	loadTexture(textureAxe, "graphics/new_axe.png");
	Sprite spriteAxe(textureAxe);
	spriteAxe.setOrigin({ 16, 8 });

	// Flying log
	Texture textureLog;
	loadTexture(textureLog, "graphics/new_log.png");
	Sprite spriteLog(textureLog);
	spriteLog.setScale({ LOG_SCALE, LOG_SCALE });
	spriteLog.setPosition({ TREE_X, LOG_Y });
	bool logActive = false;
	float logSpeedX = LOG_SPEED_X;
	float logSpeedY = LOG_SPEED_Y;

	// Bee and clouds (NPC = decorative non-player characters)
	Texture textureBee;
	loadTexture(textureBee, "graphics/new_bee.png");
	Texture textureCloud;
	loadTexture(textureCloud, "graphics/new_cloud.png");

	NPC NPCTable[NUM_NPC] = {
		NPC(textureBee,   1000, 400, -1, 2000, 3),   // bee: enters from the right
		NPC(textureCloud,  100, 200,  1, -300, 4),   // 3 clouds at different heights
		NPC(textureCloud,  250, 200,  1, -300, 4),
		NPC(textureCloud,  500, 200,  1, -300, 4)
	};

	// Branches: 6 sprites that share the same texture
	Texture textureBranch;
	loadTexture(textureBranch, "graphics/new_branch.png");
	Side branchPositions[NUM_BRANCHES];
	Sprite branches[NUM_BRANCHES] = { Sprite(textureBranch), Sprite(textureBranch), Sprite(textureBranch),
									  Sprite(textureBranch), Sprite(textureBranch), Sprite(textureBranch) };
	for (int i = 0; i < NUM_BRANCHES; i++) {
		// Origin in the centre, so the sprite can be mirrored without moving it
		branches[i].setOrigin({ BRANCH_HALF_WIDTH, 40 });
	}
	clearBranches(branchPositions);
	updateBranchSprites(branchPositions, branches);

	//--------------------------------------------------------
	//  FONT AND HUD
	//--------------------------------------------------------
	Font font;
	if (!font.openFromFile("fonts/KOMIKAP_.ttf")) {
		std::cerr << "ERROR: cannot load the font fonts/KOMIKAP_.ttf" << std::endl;
		return EXIT_FAILURE;
	}
	HUD hud(font);
	hud.showMessage("Press Enter to start!", "Left / Right arrows: chop     Esc: quit");

	//--------------------------------------------------------
	//  SOUNDS
	//--------------------------------------------------------
	SoundBuffer chopBuffer, deathBuffer, outOfTimeBuffer;
	loadSound(chopBuffer, "sound/chop.wav");
	loadSound(deathBuffer, "sound/death.wav");
	loadSound(outOfTimeBuffer, "sound/out_of_time.wav");
	Sound chop(chopBuffer);
	Sound death(deathBuffer);
	Sound outOfTime(outOfTimeBuffer);

	//--------------------------------------------------------
	//  GAME VARIABLES
	//--------------------------------------------------------
	Clock clock;
	bool paused = true;
	int score = 0;
	float timeRemaining = START_TIME;
	RectangleShape timeBar(Vector2f(TIME_BAR_WIDTH, TIME_BAR_HEIGHT));
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition({ WINDOW_WIDTH / 2 - TIME_BAR_WIDTH / 2, 980 });
	float timeBarWidthPerSecond = TIME_BAR_WIDTH / START_TIME;
	Side playerSide = Side::LEFT;

	//--------------------------------------------------------
	//  GAME ACTIONS (lambdas that share the variables above)
	//--------------------------------------------------------

	// Puts the player and the axe on one side of the tree
	auto placePlayer = [&](Side side) {
		playerSide = side;
		if (side == Side::LEFT) {
			spritePlayer.setPosition({ PLAYER_LEFT_X, PLAYER_Y });
			spriteAxe.setPosition({ AXE_LEFT_X, AXE_Y });
			spriteAxe.setScale({ AXE_SCALE, AXE_SCALE });
		}
		else {
			spritePlayer.setPosition({ PLAYER_RIGHT_X, PLAYER_Y });
			spriteAxe.setPosition({ AXE_RIGHT_X, AXE_Y });
			spriteAxe.setScale({ -AXE_SCALE, AXE_SCALE });   // mirrored: it points to the left
		}
	};

	// Starts (or restarts) a game
	auto startGame = [&]() {
		paused = false;
		score = 0;
		timeRemaining = START_TIME;
		clearBranches(branchPositions);
		updateBranchSprites(branchPositions, branches);
		logActive = false;
		spriteRIP.setPosition({ 0, 3000 });          // hide the tombstone
		placePlayer(Side::LEFT);
		hud.setScore(score);
	};

	// Ends the game with a message; squished = true also shows the tombstone
	auto endGame = [&](const std::string& message, bool squished) {
		paused = true;
		hud.showMessage(message, "Press Enter to play again");
		if (squished) {
			// Tombstone on the side where the player died; player and axe disappear
			float ripWidth = 140.f * RIP_SCALE;
			float ripX = (playerSide == Side::LEFT) ? TREE_X - ripWidth - 20.f
				: TREE_X + TREE_WIDTH + 20.f;
			spriteRIP.setPosition({ ripX, TREE_BOTTOM - 150.f * RIP_SCALE });
			spritePlayer.setPosition({ 3000, PLAYER_Y });
			spriteAxe.setPosition({ 3000, AXE_Y });
			death.play();
		}
		else {
			outOfTime.play();
		}
	};

	// One chop: the player moves to 'side', the tree goes down one position
	auto chopTree = [&](Side side) {
		placePlayer(side);
		score++;
		// Add time: less and less as the score grows (float division on purpose)
		timeRemaining = std::min(MAX_TIME, timeRemaining + 2.0f / score + 0.15f);
		updateBranches(branchPositions);
		updateBranchSprites(branchPositions, branches);
		hud.setScore(score);

		// The log flies to the opposite side of the player
		spriteLog.setPosition({ TREE_X, LOG_Y });
		logSpeedX = (side == Side::LEFT) ? LOG_SPEED_X : -LOG_SPEED_X;
		logSpeedY = LOG_SPEED_Y;
		logActive = true;
		chop.play();

		// Has a branch reached the player's level, on the player's side?
		if (branchPositions[NUM_BRANCHES - 1] == playerSide)
			endGame("SQUISHED!", true);
	};

	// Initial scene: the player waits on the left of the tree
	placePlayer(Side::LEFT);
	spriteRIP.setPosition({ 0, 3000 });

	while (window.isOpen())
	{

		/*****************************************
				Handle the player's input
		*****************************************/

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
					window.close();
				}
				if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && paused) {
					startGame();
				}
				if (!paused)
				{
					if (keyPressed->scancode == sf::Keyboard::Scancode::Left)
						chopTree(Side::LEFT);
					else if (keyPressed->scancode == sf::Keyboard::Scancode::Right)
						chopTree(Side::RIGHT);
				}
			}
		}

		/*****************************************
					Update the scene
		*****************************************/
		// Measure time
		Time dt = clock.restart();

		// The decorative NPCs always move, even when the game is paused
		for (int i = 0; i < NUM_NPC; i++)
			updateNPC(NPCTable[i], dt.asSeconds());

		if (!paused) {
			// Time left
			timeRemaining -= dt.asSeconds();
			if (timeRemaining <= 0) {
				timeRemaining = 0;
				endGame("Out of time!", false);
			}

			// Move the flying log
			if (logActive)
			{
				spriteLog.move({ logSpeedX * dt.asSeconds(), logSpeedY * dt.asSeconds() });
				if (spriteLog.getPosition().x < -300 || spriteLog.getPosition().x > 2100)
					logActive = false;
			}
		}
		timeBar.setSize(Vector2f(timeBarWidthPerSecond * timeRemaining, TIME_BAR_HEIGHT));
		hud.update(dt.asSeconds(), timeRemaining);

		/*****************************************
					Draw the scene
		*****************************************/

		// Clear everything from the last frame
		window.clear();

		// Draw our game scene here, from back to front
		window.draw(spriteBackground);

		// Branches (behind the trunk, so they seem to grow from it)
		for (int i = 0; i < NUM_BRANCHES; i++)
			window.draw(branches[i]);

		// Clouds
		for (int i = 1; i < NUM_NPC; i++)
			window.draw(NPCTable[i].sprite);

		// Tree, tombstone, player and axe
		window.draw(spriteTree);
		window.draw(spriteRIP);
		window.draw(spritePlayer);
		window.draw(spriteAxe);
		if (logActive)
			window.draw(spriteLog);

		// The bee flies in front of everything
		window.draw(NPCTable[0].sprite);

		// HUD: score, FPS/time, message and time bar
		hud.draw(window, paused);
		window.draw(timeBar);

		// Show everything we just drew
		window.display();
	}

	return 0;
}
