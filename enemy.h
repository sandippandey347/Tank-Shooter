#pragma once
#include <SFML/Graphics.hpp>
class Enemy
{
public:
    sf::Sprite shape; // tank body/hull (kept as "shape" since Game.cpp references it directly)
    int hp;
    bool alive;
    float shootTimer;
    Enemy(const sf::Texture& bodyTexture);

    // Assign the rotating turret/barrel texture (tank body texture is set in the constructor).
    void setTurretTexture(const sf::Texture& texture);
    void update(sf::Vector2f target,
                float speed,
                float stopDistance,
                float deltaTime);

    bool canShoot(float cooldown);

    // World-space position of the turret's muzzle tip, for spawning bullets.
    sf::Vector2f getMuzzlePosition() const;

    float getAimAngle() const;

    void draw(sf::RenderWindow& window);

private:
    sf::Sprite turret;

    float bodyAngle;
    float aimAngle;  
};
