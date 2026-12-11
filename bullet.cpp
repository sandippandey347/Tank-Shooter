#include "Bullet.h"
namespace
{
    constexpr float BULLET_SCALE = 0.2f;
}

Bullet::Bullet(const sf::Texture& texture)
    : shape(texture)
{
    speed = 900.f;
    alive = true;

    shape.setScale({BULLET_SCALE, BULLET_SCALE});

    sf::FloatRect bounds = shape.getLocalBounds();

    shape.setOrigin({
        bounds.size.x / 2.f,
        bounds.size.y / 2.f
    });
}
void Bullet::update(float deltaTime)
{
    shape.move(direction * speed * deltaTime);
}

void Bullet::draw(sf::RenderWindow& window)
{
    window.draw(shape, sf::RenderStates(sf::BlendAdd));
}
