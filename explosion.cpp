#include "Explosion.h"

Explosion::Explosion(const std::array<sf::Texture, 5>& frames, sf::Vector2f position, float scale)
    : frameTextures(&frames)
    , sprite(frames[0])
    , currentFrame(0)
    , timer(0.f)
    , frameDuration(0.06f)
    , finished(false)
{
    sf::Vector2u size = frames[0].getSize();
    sprite.setOrigin({size.x / 2.f, size.y / 2.f});
    sprite.setScale({scale, scale});
    sprite.setPosition(position);
}

void Explosion::update(float dt)
{
    if (finished)
        return;

    timer += dt;

    if (timer < frameDuration)
        return;

    timer = 0.f;
    currentFrame++;

    if (currentFrame >= static_cast<int>(frameTextures->size()))
    {
        finished = true;
        return;
    }

    const sf::Texture& texture = (*frameTextures)[currentFrame];
    sprite.setTexture(texture, true);

    sf::Vector2u size = texture.getSize();
    sprite.setOrigin({size.x / 2.f, size.y / 2.f});
}

void Explosion::draw(sf::RenderWindow& window)
{
    if (!finished)
        window.draw(sprite);
}

bool Explosion::isFinished() const
{
    return finished;
}
