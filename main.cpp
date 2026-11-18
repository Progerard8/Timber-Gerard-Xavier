#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

const int MAX_NPCS = 10;
struct NPC
{
    sf::Sprite sprite;
    float x;
    float speed;
    NPC(const sf::Texture& texture) : sprite(texture), x(0.0f), speed(0.0f) {}
};

void updateNPC(NPC& npc, float deltaTime);

int main() {

    bool isPaused = false;

    std::cout << "hola";
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Depuració SFML");
    sf::Texture texture;
    texture.loadFromFile("graphics/little.png");

    NPC npcs[MAX_NPCS] = { NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture), NPC(texture) };
    int numNPCs = 1;

    npcs[0].x = 400.0f;
    npcs[0].speed = 0.1f;

    sf::Clock clock;

    bool running = true;

        while (running)
        {
            float deltaTime = clock.restart().asSeconds();


            /****************************************
                Handle player input
            ****************************************/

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
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        isPaused = !isPaused;
                    }

                }

            }
            if (isPaused == false) {

                for (int i = 0; i < numNPCs; ++i)
                {
                    NPC npc = npcs[i];
                    updateNPC(npcs[i], deltaTime);
                }
            }
            window.clear();

            for (int i = 0; i < numNPCs; ++i) {
                window.draw(npcs[i].sprite);
            }

            window.display();
        }
    
    return 0;
}

void updateNPC(NPC& npc, float deltaTime) {
    npc.x += npc.speed * deltaTime;
    npc.sprite.setPosition({ npc.x, 300.0f });
}
