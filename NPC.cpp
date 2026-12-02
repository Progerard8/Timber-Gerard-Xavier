// NPC.cpp
#include "NPC.h"
#include <cstdlib>

/// <summary>
/// Moves an NPC (bee or cloud) across the screen. If it is not active, it is reset
/// to a random height and speed. If it moves off-screen, it is deactivated.
/// </summary>
/// <param name="npc">data of the NPC to update</param>
/// <param name="dt">time elapsed since the previous frame, in seconds</param>
void updateNPC(NPC& npc, float dt) {
	if (!npc.active) {
		// Random speed between maxSpeed/2 and 1.5*maxSpeed, in the NPC direction
		npc.speed = ((rand() % npc.maxSpeed) + npc.maxSpeed / 2) * npc.sentit;
		float height = static_cast<float>(rand() % npc.maxHeight);
		npc.sprite.setPosition({ npc.posicioInicialX, height });
		npc.active = true;
	}
	else {
		npc.sprite.setPosition({
			npc.sprite.getPosition().x + npc.speed * dt,
			npc.sprite.getPosition().y
			});
		// Off-screen: it will be prepared again in the next call
		if (npc.sprite.getPosition().x < -400 || npc.sprite.getPosition().x > 2100)
			npc.active = false;
	}
}
