#include "Obstacle.h"

Obstacle::Obstacle(sf::Vector2f position, sf::Vector2f size)
    : bounds(position, size)
{
}

sf::FloatRect Obstacle::getBounds() const
{
    return bounds;
}

bool Obstacle::blocks(const sf::FloatRect& other) const
{
    return other.findIntersection(bounds).has_value();
}