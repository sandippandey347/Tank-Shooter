#include "EnemyBullet.h"
namespace
{
    constexpr float BULLET_SCALE = 0.2f;
}

EnemyBullet::EnemyBullet(const sf::Texture& texture)
{
    speed = 600.f;
    alive = true;

    sf::Vector2u texSize = texture.getSize();

    shape.setSize({
        texSize.x * BULLET_SCALE,
        texSize.y * BULLET_SCALE
    });

    shape.setOrigin({
        (texSize.x * BULLET_SCALE) / 2.f,
        (texSize.y * BULLET_SCALE) / 2.f
    });

    shape.setTexture(&texture);
}

void EnemyBullet::update(float deltaTime)
{
    shape.move(direction * speed * deltaTime);
}

void EnemyBullet::draw(sf::RenderWindow& window)
{
    window.draw(shape, sf::RenderStates(sf::BlendAdd));
}
