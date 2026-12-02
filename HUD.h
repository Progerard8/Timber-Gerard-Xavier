// HUD.h
// Texts shown on the screen: score, central message and FPS/time information.
#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class HUD {
public:
	explicit HUD(const sf::Font& font);

	// Updates the "Score = N" text (call it only when the score changes)
	void setScore(int score);

	// Sets the big centred message and the small hint under it
	void showMessage(const std::string& message, const std::string& hint);

	// Counts frames and refreshes the FPS / time text a few times per second
	// (not every frame, to keep the text readable and cheap to update).
	void update(float dt, float timeRemaining);

	// Draws the score and the FPS text; the message only if showMessage is true.
	void draw(sf::RenderTarget& target, bool showMessage) const;

private:
	static void centreText(sf::Text& text, float x, float y);

	sf::Text scoreText;
	sf::Text messageText;
	sf::Text hintText;
	sf::Text statsText;

	float elapsed;   // seconds since the last refresh of the statistics
	int   frames;    // frames drawn since the last refresh
};
