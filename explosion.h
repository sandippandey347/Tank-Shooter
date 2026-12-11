#pragma once

#include <SFML/Graphics.hpp>
#include <array>

class Explosion
{
public:
    // frames must outlive this Explosion (Game owns them for its whole lifetime).
    Explosion(const std::array<sf::Texture, 5>& frames, sf::Vector2f position, float scale);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    bool isFinished() const;

private:
    const std::array<sf::Texture, 5>* frameTextures;
    sf::Sprite sprite;

    int currentFrame;
    float timer;
    float frameDuration;
    bool finished;
};
