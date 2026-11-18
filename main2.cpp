///// <summary>
///// Timber!!!: the player chops the tree while switching between left and right.
///// Each chop increases the score and adds a little time. The player must avoid
///// branches on their current side. The game ends if a branch hits the player
///// or if time runs out.
/////  </summary>
//
//// Include the required libraries 
//#include <SFML/Graphics.hpp>
//#include <SFML/Audio.hpp>
//#include <iostream>
//
//// Allow SFML names to be used without the sf:: prefix
//using namespace sf;
//using namespace std;
//
//// Define game constants 
//const int WINDOW_WIDTH = 1920;
//const int WINDOW_HEIGHT = 1080;
//const int NUM_NPC = 4;
//
////=============================================
////      NPC STRUCTURE (BEE / CLOUDS)
////=============================================
//struct NPC {
//	Sprite sprite;
//	bool active;
//	float speed;
//	int maxHeight;
//	int maxSpeed;
//	int sentit; // 1 = right, -1 = left
//	float posicioInicialX;
//	// Initialize the member variables in the constructor
//	NPC(Texture& texture, int maxHeight_, int maxSpeed_, int sentit_, float posicioInicialX_)
//		: sprite(texture), active(false), speed(0),
//		maxHeight(maxHeight_), maxSpeed(maxSpeed_),
//		sentit(sentit_), posicioInicialX(posicioInicialX_) {
//	}
//};
////=============================================
////      FUNCTION PROTOTYPES
////=============================================
//void updateNPC(NPC&, float);
//
//
//int main()
//{
//	// Create a video mode variable
//	VideoMode vm({ WINDOW_WIDTH, WINDOW_HEIGHT });
//
//	// Create and open a window for the game
//	RenderWindow window(vm, "Timber!!!", sf::State::Windowed);
//
//	// Create a texture to hold a graphic on the GPU
//	Texture textureBackground;
//
//	// Create the background
//	// Load a graphic into the texture
//	textureBackground.loadFromFile("graphics/background.png");
//	// Create a sprite and attach the texture to it
//	Sprite spriteBackground(textureBackground);
//	// Position the background sprite at the top-left corner
//	spriteBackground.setPosition({ 0, 0 });
//
//	// Make a tree sprite
//	Texture textureTree;
//	textureTree.loadFromFile("graphics/tree.png");
//	Sprite spriteTree(textureTree);
//	spriteTree.setPosition({ 810, 0 });
//
//	// Load the textures for the bee and the clouds
//	Texture textureBee;
//	textureBee.loadFromFile("graphics/bee.png");
//	Texture textureCloud;
//	textureCloud.loadFromFile("graphics/cloud.png");
//
//	// Create and initialize the NPC array
//	NPC NPCTable[NUM_NPC] = {
//	NPC(textureBee, 1000, 400, -1, 2000),
//	NPC(textureCloud, 100, 200, 1, -200),
//	NPC(textureCloud, 250, 200, 1, -200),
//	NPC(textureCloud, 500, 200, 1, -200)
//	};
//
//	// Variable used to measure time in the game loop
//	Clock clock;
//
//	// Game loop
//	while (window.isOpen())
//	{
//
//		/****************************************
//			Handle player input
//		****************************************/
//
//		while (const optional event = window.pollEvent())
//		{
//			if (event->is<sf::Event::Closed>())
//			{
//				window.close();
//			}
//			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
//			{
//				if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
//					window.close();
//				}
//			}
//
//		}
//
//		/*****************************************
//					Update the scene
//		*****************************************/
//		// Measure time
//		Time dt = clock.restart();
//
//		// Update the moving entities
//		updateNPC(NPCTable[0], dt.asSeconds());
//		updateNPC(NPCTable[1], dt.asSeconds());
//		updateNPC(NPCTable[2], dt.asSeconds());
//		updateNPC(NPCTable[3], dt.asSeconds());
//
//		/*****************************************
//					Draw the scene
//		*****************************************/
//		// Draw the scene from back to front: background, clouds, tree, and bee.
//
//		// Clear everything from the last frame
//		window.clear();
//
//		// Draw our game scene here
//		window.draw(spriteBackground);
//
//		// Draw the clouds
//		for (int i = 1; i < NUM_NPC; i++) {
//			window.draw(NPCTable[i].sprite);
//		}
//
//		// Draw the tree
//		window.draw(spriteTree);
//
//		// Draw the bee
//		window.draw(NPCTable[0].sprite);
//
//		// Show everything we just drew
//		window.display();
//	}
//
//	return 0;
//}
//
///// <summary>
///// Moves an NPC across the screen and respawns it after it leaves the screen.
///// </summary>
///// <param name="npc">The bee or cloud to update.</param>
///// <param name="dt">Time elapsed since the previous frame, in seconds.</param>
//void updateNPC(NPC& npc, float dt) {
//	// If the NPC is inactive, prepare it to re-enter the screen
//	if (!npc.active) {
//		// Recalculate the speed, height, and sprite position
//		// Generate a random speed and adjust it using the NPC's direction setting.
//		npc.speed = ((rand() % npc.maxSpeed) + npc.maxSpeed / 2) * npc.sentit;
//		float height = rand() % npc.maxHeight;
//		npc.sprite.setPosition({ npc.posicioInicialX, height });
//		// Activate the NPC
//		npc.active = true;
//	}
//	else {
//		// Update the sprite's position
//		npc.sprite.setPosition({
//			npc.sprite.getPosition().x + npc.speed * dt,
//			npc.sprite.getPosition().y
//			});
//		if (npc.sprite.getPosition().x < -200 || npc.sprite.getPosition().x > 2000)
//			// If the sprite has left the screen, mark it as inactive
//			npc.active = false;
//	}
//}
