#pragma once
#include <SFML/Graphics.hpp>

class Player
{
private:
    sf::Sprite body;
    sf::Sprite turret;

    float speed;
    float angle;      
    float bodyAngle;  

    bool moving;

public:
    Player(const sf::Texture& bodyTexture);

    void setTurretTexture(const sf::Texture& texture);

    void setPosition(sf::Vector2f position);

    void move(sf::Vector2f movement);

    void rotate(sf::Vector2f mousePos);

    void update(float dt);

    sf::Sprite& getSprite();

    sf::Vector2f getPosition() const;

    void setScale(sf::Vector2f scale);

    sf::FloatRect getGlobalBounds() const;

    sf::FloatRect getCollisionBounds() const;

    float getAngle() const;

    sf::Vector2f getMuzzlePosition() const;

    void draw(sf::RenderWindow& window);
};
