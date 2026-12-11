#include "Player.h"
#include <cmath>
namespace
{
    constexpr float PI = 3.14159265f;
    constexpr float TANK_SCALE = 1.7f;

    constexpr float TURRET_BARREL_LENGTH = 26.f;
    constexpr float TURRET_PIVOT_INSET = 6.f;
}

Player::Player(const sf::Texture& bodyTexture)
    : body(bodyTexture)
    , turret(bodyTexture)
{
    speed = 300.f;
    angle = -90.f; 
    bodyAngle = -90.f;
    moving = false;

    sf::Vector2u bodySize = bodyTexture.getSize();
    body.setOrigin({bodySize.x / 2.f, bodySize.y / 2.f});
    body.setScale({TANK_SCALE, TANK_SCALE});
    body.setRotation(sf::degrees(bodyAngle + 90.f));
}

void Player::setTurretTexture(const sf::Texture& texture)
{
    turret.setTexture(texture, true);
    sf::Vector2u turretSize = texture.getSize();
    turret.setOrigin({turretSize.x / 2.f, turretSize.y - TURRET_PIVOT_INSET});
    turret.setScale({TANK_SCALE, TANK_SCALE});
    turret.setRotation(sf::degrees(angle + 90.f));
}

void Player::setPosition(sf::Vector2f position)
{
    body.setPosition(position);
    turret.setPosition(position);
}

void Player::setScale(sf::Vector2f scale)
{
    body.setScale(scale);
    turret.setScale(scale);
}

void Player::move(sf::Vector2f movement)
{
    moving = (movement.x != 0.f || movement.y != 0.f);

    if (moving)
    {
        bodyAngle = std::atan2(movement.y, movement.x) * 180.f / PI;
        body.setRotation(sf::degrees(bodyAngle + 90.f));
    }

    body.move(movement);
    turret.move(movement);
}

void Player::update(float dt)
{
    (void)dt;
}

void Player::rotate(sf::Vector2f mousePos)
{
    sf::Vector2f center = body.getPosition();

    angle = std::atan2(
        mousePos.y - center.y,
        mousePos.x - center.x
    ) * 180.f / PI;

    turret.setRotation(sf::degrees(angle + 90.f));
    turret.setPosition(center);
}

sf::Sprite& Player::getSprite()
{
    return body;
}

sf::Vector2f Player::getPosition() const
{
    return body.getPosition();
}

sf::FloatRect Player::getGlobalBounds() const
{
    return body.getGlobalBounds();
}

sf::FloatRect Player::getCollisionBounds() const
{
    auto bounds = body.getGlobalBounds();

    bounds.position.x += bounds.size.x * 0.15f;
    bounds.position.y += bounds.size.y * 0.15f;
    bounds.size.x *= 0.7f;
    bounds.size.y *= 0.7f;

    return bounds;
}

float Player::getAngle() const
{
    return angle;
}

sf::Vector2f Player::getMuzzlePosition() const
{
    float rad = angle * PI / 180.f;
    float tipDistance = (TURRET_BARREL_LENGTH - TURRET_PIVOT_INSET) * TANK_SCALE + 30.f;

    return body.getPosition() + sf::Vector2f(std::cos(rad), std::sin(rad)) * tipDistance;
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(body);
    window.draw(turret);
}