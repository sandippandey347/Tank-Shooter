#include "Enemy.h"
#include <cmath>

namespace
{
    constexpr float PI = 3.14159265f;
    constexpr float TANK_SCALE = 1.3f;
    constexpr float TURRET_BARREL_LENGTH = 26.f;
    constexpr float TURRET_PIVOT_INSET = 6.f;
}

Enemy::Enemy(const sf::Texture& bodyTexture)
    : shape(bodyTexture)
    , turret(bodyTexture) // placeholder texture until setTurretTexture() is called
{
    hp = 2;
    alive = true;
    shootTimer = 0.f;
    bodyAngle = 90.f; // facing down initially
    aimAngle = 90.f;

    
    sf::Vector2u bodySize = bodyTexture.getSize();
    shape.setOrigin({bodySize.x / 2.f, bodySize.y / 2.f});
    shape.setScale({TANK_SCALE, TANK_SCALE});
    shape.setRotation(sf::degrees(bodyAngle + 90.f));
}

void Enemy::setTurretTexture(const sf::Texture& texture)
{
    turret.setTexture(texture, true);

    sf::Vector2u turretSize = texture.getSize();

    // Pivot near the base of the barrel so it rotates around the tank's center,
    // not around the middle of the barrel sprite.
    turret.setOrigin({turretSize.x / 2.f, turretSize.y - TURRET_PIVOT_INSET});
    turret.setScale({TANK_SCALE, TANK_SCALE});
    turret.setRotation(sf::degrees(aimAngle + 90.f));
}

void Enemy::update(sf::Vector2f target,
                    float speed,
                    float stopDistance,
                    float deltaTime)
{
    sf::Vector2f dir = target - shape.getPosition();
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (len > 0.f)
    {
        dir /= len;

        // The turret always tracks the player, whether the tank is moving or holding position.
        aimAngle = std::atan2(dir.y, dir.x) * 180.f / PI;

        // Only advance (and turn the hull) while outside shooting range.
        if (len > stopDistance)
        {
            shape.move(dir * speed * deltaTime);
            bodyAngle = aimAngle;
        }
    }

    shape.setRotation(sf::degrees(bodyAngle + 90.f));

    turret.setPosition(shape.getPosition());
    turret.setRotation(sf::degrees(aimAngle + 90.f));

    // Count time for next shot
    shootTimer += deltaTime;
}

bool Enemy::canShoot(float cooldown)
{
    if (shootTimer >= cooldown)
    {
        shootTimer = 0.f;
        return true;
    }

    return false;
}

sf::Vector2f Enemy::getMuzzlePosition() const
{
    float rad = aimAngle * PI / 180.f;
    float tipDistance = (TURRET_BARREL_LENGTH - TURRET_PIVOT_INSET) * TANK_SCALE + 30.f;

    return shape.getPosition() + sf::Vector2f(std::cos(rad), std::sin(rad)) * tipDistance;
}

float Enemy::getAimAngle() const
{
    return aimAngle;
}

void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(shape);
    window.draw(turret);
}
