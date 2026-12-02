// HUD.cpp
#include "HUD.h"
#include "Constants.h"
#include <iomanip>
#include <sstream>

// The statistics (FPS and time) are refreshed this many seconds
static const float STATS_REFRESH = 0.25f;

HUD::HUD(const sf::Font& font)
	: scoreText(font), messageText(font), hintText(font), statsText(font),
	elapsed(0.f), frames(0)
{
	scoreText.setCharacterSize(100);
	scoreText.setString("Score = 0");
	scoreText.setFillColor(sf::Color::White);
	scoreText.setPosition({ 20.f, 20.f });

	messageText.setCharacterSize(75);
	messageText.setFillColor(sf::Color::White);

	hintText.setCharacterSize(40);
	hintText.setFillColor(sf::Color(220, 220, 220));

	statsText.setCharacterSize(40);
	statsText.setFillColor(sf::Color::White);
	statsText.setString("FPS: 0   Time: 0.0");
	statsText.setPosition({ WINDOW_WIDTH - 560.f, 20.f });
}

void HUD::setScore(int score) {
	std::stringstream ss;
	ss << "Score = " << score;
	scoreText.setString(ss.str());
}

void HUD::showMessage(const std::string& message, const std::string& hint) {
	messageText.setString(message);
	hintText.setString(hint);
	// Centre both texts: message on the middle of the screen, hint just below
	centreText(messageText, WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 40.f);
	centreText(hintText, WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 50.f);
}

void HUD::update(float dt, float timeRemaining) {
	frames++;
	elapsed += dt;
	if (elapsed >= STATS_REFRESH) {
		int fps = static_cast<int>(frames / elapsed + 0.5f);
		std::stringstream ss;
		ss << "FPS: " << fps << "   Time: " << std::fixed << std::setprecision(1)
			<< (timeRemaining > 0.f ? timeRemaining : 0.f);
		statsText.setString(ss.str());
		elapsed = 0.f;
		frames = 0;
	}
}

void HUD::draw(sf::RenderTarget& target, bool showMessage) const {
	target.draw(scoreText);
	target.draw(statsText);
	if (showMessage) {
		target.draw(messageText);
		target.draw(hintText);
	}
}

/// <summary>
/// Sets the origin of the text to its centre and places it at (x, y).
/// It must be called every time the string changes, because the size changes.
/// </summary>
void HUD::centreText(sf::Text& text, float x, float y) {
	sf::FloatRect rect = text.getLocalBounds();
	text.setOrigin({ rect.position.x + rect.size.x / 2.0f,
					 rect.position.y + rect.size.y / 2.0f });
	text.setPosition({ x, y });
}
