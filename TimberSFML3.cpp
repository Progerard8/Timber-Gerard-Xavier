// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <sstream>
#include <ctime>
#include <iostream>

// Make code easier to type with "using namespace"
using namespace sf;

// Define a game constant 
const int WINDOW_WIDTH = 1920;
const int WINDOW_HEIGHT = 1080;
const int NUM_NPC = 4;
const float timeBarStartWidth = 400;
const float timeBarHeight = 80;
const int NUM_BRANCHES = 6;
const float AXE_POSITION_LEFT = 700;
const float AXE_POSITION_RIGHT = 1075;


//enumeration for the side of the tree
enum class Side { LEFT, RIGHT, NONE };

//============================================================
// ESTRUCTURA NPC (ABELLA / NÚVOLS)
//============================================================
struct NPC {
	Sprite sprite;
	bool active;
	float speed;
	int maxHeight;
	int maxSpeed;
	int sentit; // 1 = dreta, -1 = esquerra
	float posicioInicialX;
	//iniciar les variables durant la funció main
	NPC(Texture& texture, int maxHeight_, int maxSpeed_, int sentit_, float posicioInicialX_)
		: sprite(texture), active(false), speed(0),
		maxHeight(maxHeight_), maxSpeed(maxSpeed_),
		sentit(sentit_), posicioInicialX(posicioInicialX_) {}
};
//============================================================
// PROTOTIPS DE FUNCIONS
//============================================================

void updateNPC(NPC&, float);
void updateBranchSprites(Side[], Sprite[]);
void updateBranches(Side branchPositions[], int seed);

//============================================================
// Joc
//============================================================
int main()
{
	// Create a video mode object
	VideoMode vm({ WINDOW_WIDTH, WINDOW_HEIGHT });

	// Create and open a window for the game
	RenderWindow window(vm, "Timber!!!", sf::State::Windowed);

	// Create a texture to hold a graphic on the GPU
	Texture textureBackground;

	// Load a graphic into the texture
	textureBackground.loadFromFile("graphics/new_background.png");

	// Create a sprite and Attach the texture to the sprite
	Sprite spriteBackground(textureBackground);

	// Set the spriteBackground to cover the screen
	spriteBackground.setPosition({ 0, 0 });
	spriteBackground.setScale({3,2.25});

	// Make a tree sprite
	Texture textureTree;
	textureTree.loadFromFile("graphics/new_tree.png");
	Sprite spriteTree(textureTree);
	spriteTree.setPosition({810, 0});
	spriteTree.setScale({4,4});

	// Make a RIP sprite
	Texture textureRIP;
	textureRIP.loadFromFile("graphics/rip.png");
	Sprite spriteRIP(textureRIP);
	spriteRIP.setPosition({ 810, 0 });
	// Make a player sprite
	Texture texturePlayer;
	texturePlayer.loadFromFile("graphics/player.png");
	Sprite spritePlayer(texturePlayer);
	spritePlayer.setPosition({ 810, 720 });
	// Prepare the axe
	Texture textureAxe;
	textureAxe.loadFromFile("graphics/new_axe.png");
	Sprite spriteAxe(textureAxe);
	spriteAxe.setPosition({ 810, 840 });
	spriteAxe.setScale({ 2.5,2.5 });
	
	// Prepare the flying log
	Texture textureLog;
	textureLog.loadFromFile("graphics/new_log.png");
	Sprite spriteLog(textureLog);
	spriteLog.setPosition({ 810, 720 });
	bool logActive = false;
	float logSpeedX = 1000;
	float logSpeedY = -1500;

	// Prepare the bee
	Texture textureBee;
	textureBee.loadFromFile("graphics/bee.png");

	// make 3 cloud sprites from 1 texture
	Texture textureCloud;
	textureCloud.loadFromFile("graphics/new_cloud.png");

	NPC NPCTable[NUM_NPC] = {
	NPC (textureBee, 1000, 400, -1, 2000),
	NPC(textureCloud, 100, 200, 1, -200),
	NPC(textureCloud, 250, 200, 1, -200),
	NPC(textureCloud, 500, 200, 1, -200)
	};

	Font font("fonts/KOMIKAP_.ttf");
	Text messageText(font);
	messageText.setString("Press Enter to start!");
	messageText.setCharacterSize(75);
	messageText.setFillColor(Color::White);
	FloatRect textRect = messageText.getLocalBounds();
	messageText.setOrigin({ textRect.position.x + textRect.size.x / 2.0f,
							textRect.position.y + textRect.size.y / 2.0f });
	messageText.setPosition({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	Text scoreText(font);
	scoreText.setCharacterSize(100);
	scoreText.setString("Score = 0");
	scoreText.setFillColor(Color::White);
	scoreText.setPosition({ 20, 20 });

	// Variables to control 
	Clock clock;
	bool paused = true;
	int score = 0;
	float timeRemaining = 6.0f;
	RectangleShape timeBar(Vector2f(timeBarStartWidth, timeBarHeight));
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition({ WINDOW_WIDTH / 2 - timeBarStartWidth / 2, 980 });
	float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;
	Side playerSide = Side::LEFT;

	//--------------------------------------------------------
	//  CONFIGURACIÓ BRANQUES
	//--------------------------------------------------------
	Texture textureBranch("graphics/new_branch.png");
	Side branchPositions[NUM_BRANCHES];
	Sprite branches[NUM_BRANCHES] = { Sprite(textureBranch),Sprite(textureBranch),Sprite(textureBranch),
	Sprite(textureBranch),Sprite(textureBranch),Sprite(textureBranch) };
	for (int i = 0; i < NUM_BRANCHES; i++) {
		branches[i].setPosition({ -2000, -2000 });
		// Set the sprite's origin to dead centre
		// We can then spin it round without changing its position
		branches[i].setOrigin({ 220, 20 });
		branchPositions[i] = Side::LEFT;
	}

	// The player chopping sound
	SoundBuffer chopBuffer;
	chopBuffer.loadFromFile("sound/chop.wav");
	Sound chop(chopBuffer);


	while (window.isOpen())
	{

		/*****************************************
				Handle the players input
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
						paused = false;
						score = 0;
						timeRemaining = 6.0f;
						// Make all the branches disappear - starting point
						for (int i = 0; i < NUM_BRANCHES; i++)
							branchPositions[i] = Side::NONE;
						playerSide = Side::LEFT;
						logActive = false;

						spritePlayer.setPosition({ 675, 720 });
						spriteLog.setPosition({ 810, 720 });
						spriteRIP.setPosition({ 675, 2000 });
						spriteAxe.setPosition({ 2000, 840 });
				}
					if (!paused)
					{
						if (keyPressed->scancode == sf::Keyboard::Scancode::Left) {
							// Make sure the player is on the right
							playerSide = Side::RIGHT;
							score++;
							// Add to the amount of time remaining
							timeRemaining += (2 / score) + .15;
							spriteAxe.setPosition({ AXE_POSITION_RIGHT,spriteAxe.getPosition().y });
							spritePlayer.setPosition({ 1200, 720 });
							updateBranches(branchPositions, score);
							// Set the log flying to the left
							spriteLog.setPosition({ 810, 720 });
							logSpeedX = -5000;
							logActive = true;
							chop.play();

						}
						if (keyPressed->scancode == sf::Keyboard::Scancode::Right) {
							// Make sure the player is on the left
							playerSide = Side::LEFT;
							score++;
							// Add to the amount of time remaining
							timeRemaining += (2 / score) + .15;
							spriteAxe.setPosition({ AXE_POSITION_LEFT,spriteAxe.getPosition().y });
							spritePlayer.setPosition({ 675, 720 });
							updateBranches(branchPositions, score);
							// Set the log flying to the right
							spriteLog.setPosition({ 810, 720 });
							logSpeedX = 5000;
							logActive = true;
							chop.play();

						}
					}

			}

		}
			// Measure time
			Time dt = clock.restart();
		/*****************************************
					Update the scene
		*****************************************/
		if (!paused) {


			timeRemaining -= dt.asSeconds();
			timeBar.setSize(Vector2f(timeBarWidthPerSecond * timeRemaining, timeBarHeight));
			if (timeRemaining <= 0) {
				paused = true;
				messageText.setString("Out of time!");
				textRect = messageText.getLocalBounds();
				messageText.setOrigin({ (textRect.position.x + (textRect.size.x / 2.0f)),
										(textRect.position.y + (textRect.size.y / 2.0f)) });
			}

			// Entitats mòbils
			updateNPC(NPCTable[0], dt.asSeconds());
			updateNPC(NPCTable[1], dt.asSeconds());
			updateNPC(NPCTable[2], dt.asSeconds());
			updateNPC(NPCTable[3], dt.asSeconds());
			// Update the branch sprites
			updateBranchSprites(branchPositions, branches);
			// Check if the player has been squished by a branch
			if (branchPositions[5] == playerSide) {
				paused = true;
				spriteRIP.setPosition({ 525, 760 });
				spritePlayer.setPosition({ 2000, 660 });
				messageText.setString("SQUISHED!");
				textRect = messageText.getLocalBounds();
				messageText.setOrigin({ (textRect.position.x + (textRect.size.x / 2.0f)),
										(textRect.position.y + (textRect.size.y / 2.0f)) });

			}
			if (logActive)
			{
				spriteLog.move({
					logSpeedX * dt.asSeconds(),
					logSpeedY * dt.asSeconds()
					});

				if (spriteLog.getPosition().x < -100 ||
					spriteLog.getPosition().x > 2000)
				{
					logActive = false;
				}
			}
			std::stringstream ss;
			ss << "Score = " << score;
			scoreText.setString(ss.str());
		}
		/*****************************************
					Draw the scene
		*****************************************/

		// Clear everything from the last frame
		window.clear();

		// Draw our game scene here
		window.draw(spriteBackground);

		// Draw the branches
		for (int i = 0; i < NUM_BRANCHES; i++) {
			window.draw(branches[i]);
		}

		// Draw the clouds
		for (int i = 1; i < NUM_NPC; i++) {
			window.draw(NPCTable[i].sprite);
		}


		// Draw the tree
		window.draw(spriteTree);
		window.draw(spriteRIP);
		window.draw(spritePlayer);
		window.draw(spriteAxe);
		if (logActive)
		{
			window.draw(spriteLog);
		}
		// Drawraw the insect
		window.draw(NPCTable[0].sprite);
		// Draw the HUD
		window.draw(scoreText);
		window.draw(timeBar);
		if (paused) window.draw(messageText);

		// Show everything we just drew
		window.display();


	}

	return 0;
}

/// <summary>
/// move NPCs (bees and clouds) across the screen. If they are not active, they are reset to a random position and speed. If they move off-screen, they are deactivated.
/// </summary>
/// <param name="npc">data for the NPC to update</param>
/// <param name="dt">delta time</param>
void updateNPC(NPC& npc, float dt) {
	if (!npc.active) {
		npc.speed = ((rand() % npc.maxSpeed) + npc.maxSpeed / 2) * npc.sentit;
		float height = rand() % npc.maxHeight;
		npc.sprite.setPosition({ npc.posicioInicialX, height });
		npc.active = true;
	}
	else {
		npc.sprite.setPosition({
			npc.sprite.getPosition().x + npc.speed * dt,
			npc.sprite.getPosition().y
			});
		if (npc.sprite.getPosition().x < -200 || npc.sprite.getPosition().x > 2000)
			npc.active = false;
	}
}
/// <summary>
/// prepare the branch sprites for rendering based on the current branch positions. 
/// If a branch is on the left, it is rotated 180 degrees and positioned on the left side of the tree. 
/// If it is on the right, it is positioned on the right side of the tree. If it is none, it is moved off-screen.
/// </summary>
/// <param name="branchPositions">array of branch side (left, right, none)</param>
/// <param name="branches">array of branch sprites</param>
void updateBranchSprites(Side branchPositions[], Sprite branches[]) {
	for (int i = 0; i < NUM_BRANCHES; i++) {
		float height = i * 150;
		if (branchPositions[i] == Side::LEFT) {
			branches[i].setPosition({ 610, height });
			branches[i].setRotation(degrees(180));
		}
		else if (branchPositions[i] == Side::RIGHT) {
			branches[i].setPosition({ 1330, height });
			branches[i].setRotation(degrees(0));
		}
		else {
			branches[i].setPosition({ 3000, height });
		}
	}
}

/// <summary>
/// create a new branch position at the top of the tree and move all other branches down one position. The new branch position is randomly chosen to be left, right, or none.
/// </summary>
/// <param name="branchPositions">array of branch side (left, right, none)</param>
/// <param name="seed">random seed</param>
void updateBranches(Side branchPositions[], int seed) {
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
		branchPositions[j] = branchPositions[j - 1];

	srand((int)time(0) + seed);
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
