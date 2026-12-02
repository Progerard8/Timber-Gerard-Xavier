// NPC.h
// Decorative moving entities (the bee and the clouds).
#pragma once
#include <SFML/Graphics.hpp>

struct NPC {
	sf::Sprite sprite;
	bool  active;
	float speed;
	int   maxHeight;        // the NPC appears at a random height below this value
	int   maxSpeed;         // base value used to compute a random speed
	int   sentit;           // 1 = moves to the right, -1 = moves to the left
	float posicioInicialX;  // X position where the NPC enters the screen

	// Initialise all the member variables when the object is created
	NPC(sf::Texture& texture, int maxHeight_, int maxSpeed_, int sentit_,
		float posicioInicialX_, float scale_ = 1.f)
		: sprite(texture), active(false), speed(0),
		maxHeight(maxHeight_), maxSpeed(maxSpeed_),
		sentit(sentit_), posicioInicialX(posicioInicialX_)
	{
		sprite.setScale({ scale_, scale_ });
	}
};

// Moves an NPC across the screen. When it leaves the screen it is deactivated,
// and the next call prepares it again with a new random height and speed.
void updateNPC(NPC& npc, float dt);
