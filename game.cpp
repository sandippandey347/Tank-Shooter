#include "Game.h"
#include <cmath>
#include <algorithm>
#include <optional>
#include <string>
#include<iostream>
#include<SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
Game::Game()
    : gen(rd()),
      xDist(50.f, 1750.f),
      yDist(50.f, 1150.f),
      shootRandom(1.f, 3.f)
{
    startWindow();
    loadTextures();
    loadFont();
    setupHUD();
    setupMenu();
    loadMusic();
    loadSounds();
    initializeGame();
}
Game::~Game()
{
}
void Game::run()
{
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Enter)
                {
                    if (state == GameState::StartScreen)
                    {
                        state = GameState::Playing;
                    }
                    else if (gameOver || gameWon)
                    {
                        restartGame();
                    }
                }
            }
        }
        if (state == GameState::StartScreen)
        {
            drawStartScreen(deltaTime);
            continue;
        }

        // Keep the camera centered on the player while staying inside the map.
        const sf::Vector2f playerPosition = player->getPosition();
        worldView.setCenter({
            std::clamp(playerPosition.x, 450.f, worldWidth - 450.f),
            std::clamp(playerPosition.y, 300.f, worldHeight - 300.f)
        });
        window.setView(worldView);

if (!gameOver && !gameWon)
{
sf::Vector2f movement(0.f, 0.f);

if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    movement.y -= playerSpeed * deltaTime;

if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    movement.y += playerSpeed * deltaTime;

if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    movement.x -= playerSpeed * deltaTime;

if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    movement.x += playerSpeed * deltaTime;

sf::Vector2f oldPos = player->getPosition();
player->move(movement);

for (const auto &wall : obstacles)
{
    if (wall.blocks(player->getCollisionBounds()))
    {
        player->setPosition(oldPos);
        break;
    }
}

// Tanks shouldn't be able to drive through each other.
for (const auto& e : enemies)
{
    if (!e.alive)
        continue;

    if (player->getCollisionBounds().findIntersection(e.shape.getGlobalBounds()).has_value())
    {
        player->setPosition(oldPos);
        break;
    }
}

// Keep player within map bounds (using collision bounds for better feel)
player->update(deltaTime);
{
    sf::FloatRect playerBounds = player->getCollisionBounds();
    sf::Vector2f playerPos = player->getPosition();

    if (playerBounds.position.x < 20.f ||
        playerBounds.position.x + playerBounds.size.x > worldWidth - 20.f ||
        playerBounds.position.y < 20.f ||
        playerBounds.position.y + playerBounds.size.y > worldHeight - 20.f)
    {
        player->setPosition(oldPos);
    }
}


sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
player->rotate(mousePos);
fireTimer -= deltaTime;
if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && fireTimer <= 0.f)
{
    fireBullet(mousePos);
    fireTimer = fireCooldown;
}
if (spawnClock.getElapsedTime().asSeconds() > spawnInterval)
{
    if (totalSpawned < maxEnemies)
    {
        Enemy e(enemyBodyTexture);
        e.setTurretTexture(enemyTurretTexture);

        e.shape.setPosition(findEnemySpawnPosition());

        e.shootTimer = shootRandom(gen);

        enemies.push_back(e);
        totalSpawned++;
    }

    spawnClock.restart();
}
for (auto& e : enemies)
{
    if (!e.alive)
        continue;
sf::Vector2f oldEnemyPos = e.shape.getPosition();
    e.update(
    player->getPosition(),
    enemySpeed,
    280.f,
    deltaTime
);
for (const auto& wall : obstacles)
{
    if (wall.blocks(e.shape.getGlobalBounds()))
    {
        e.shape.setPosition(oldEnemyPos);
        break;
    }
}

if (e.shape.getGlobalBounds().findIntersection(player->getCollisionBounds()).has_value())
{
    e.shape.setPosition(oldEnemyPos);
}

for (auto& other : enemies)
{
    if (&other == &e || !other.alive)
        continue;

    if (e.shape.getGlobalBounds().findIntersection(other.shape.getGlobalBounds()).has_value())
    {
        e.shape.setPosition(oldEnemyPos);
        break;
    }
}

    sf::FloatRect enemyBounds = e.shape.getGlobalBounds();

    if (enemyBounds.position.x < 20.f)
        e.shape.move({20.f - enemyBounds.position.x, 0.f});
    if (enemyBounds.position.x + enemyBounds.size.x > worldWidth - 20.f)
        e.shape.move({worldWidth - 20.f - enemyBounds.position.x - enemyBounds.size.x, 0.f});

    if (enemyBounds.position.y < 20.f)
        e.shape.move({0.f, 20.f - enemyBounds.position.y});
    if (enemyBounds.position.y + enemyBounds.size.y > worldHeight - 20.f)
        e.shape.move({0.f, worldHeight - 20.f - enemyBounds.position.y - enemyBounds.size.y});

   float dx = player->getPosition().x - e.shape.getPosition().x;
float dy = player->getPosition().y - e.shape.getPosition().y;

float distance = std::sqrt(dx * dx + dy * dy);

if (distance <= 300.f)
{
    if (e.canShoot(1.2f))
    {
        EnemyBullet bullet(bulletTexture);

        sf::Vector2f muzzle = e.getMuzzlePosition();
        bullet.shape.setPosition(muzzle);

        sf::Vector2f dir = player->getPosition() - muzzle;

        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);

        if (len != 0.f)
            dir /= len;

        bullet.direction = dir;

        float shellAngle = std::atan2(dir.y, dir.x) * 180.f / 3.14159265f;
        bullet.shape.setRotation(sf::degrees(shellAngle));

        enemyBullets.push_back(bullet);

        playGunSound();
    }
}
}
for (auto& b : bullets)
{
    if (!b.alive)
        continue;

    b.update(deltaTime);

    sf::Vector2f bp = b.shape.getPosition();
    sf::FloatRect bs = b.shape.getGlobalBounds();

    for (auto& e : enemies)
    {
        if (!e.alive)
            continue;

        sf::FloatRect eb = e.shape.getGlobalBounds();

        bool collision =
            bp.x < eb.position.x + eb.size.x &&
            bp.x + bs.size.x > eb.position.x &&
            bp.y < eb.position.y + eb.size.y &&
            bp.y + bs.size.y > eb.position.y;

        if (collision)
        {
            b.alive = false;
            e.hp--;

            if (e.hp <= 0)
            {
                e.alive = false;
                e.shape.setPosition({-1000.f, -1000.f});
                kills++;
                spawnExplosion(eb.position + sf::Vector2f(eb.size.x / 2.f, eb.size.y / 2.f), 1.6f);
                playExplosionSound();
            }

            break;
        }
    }
}
for (auto& b : enemyBullets)
{
    if (!b.alive)
        continue;

    b.update(deltaTime);

    sf::Vector2f bp = b.shape.getPosition();
    sf::Vector2f bs = b.shape.getSize();

    sf::FloatRect ps = player->getSprite().getGlobalBounds();
    sf::Vector2f pp = player->getPosition();

    if (bp.x < pp.x + ps.size.x &&
        bp.x + bs.x > pp.x &&
        bp.y < pp.y + ps.size.y &&
        bp.y + bs.y > pp.y)
    {
        b.alive = false;
        playerHP--;
    }
}
bullets.erase(
    std::remove_if(
        bullets.begin(),
        bullets.end(),
        [](Bullet& b)
        {
            return !b.alive;
        }),
    bullets.end());

enemyBullets.erase(
    std::remove_if(
        enemyBullets.begin(),
        enemyBullets.end(),
        [](EnemyBullet& b)
        {
            return !b.alive;
        }),
    enemyBullets.end());
    if (kills >= maxEnemies && totalSpawned >= maxEnemies)
    gameWon = true;

if (playerHP <= 0 && !gameOver)
{
    gameOver = true;
    spawnExplosion(player->getPosition(), 1.8f);
    playExplosionSound();
}

} // end if (!gameOver && !gameWon)

for (auto& explosion : explosions)
    explosion.update(deltaTime);

explosions.erase(
    std::remove_if(
        explosions.begin(),
        explosions.end(),
        [](Explosion& ex)
        {
            return ex.isFinished();
        }),
    explosions.end());

activeSounds.erase(
    std::remove_if(
        activeSounds.begin(),
        activeSounds.end(),
        [](std::unique_ptr<sf::Sound>& s)
        {
            return s->getStatus() == sf::Sound::Status::Stopped;
        }),
    activeSounds.end());

updateHUD();

window.clear();
window.draw(*background);
for (const auto& prop : environmentProps)
{
    window.draw(prop);
}
player->draw(window);
for (auto& e : enemies)
{
    if (e.alive)
        e.draw(window);
}

for (auto& b : bullets)
{
    b.draw(window);
}

for (auto& b : enemyBullets)
{
    b.draw(window);
}

for (auto& explosion : explosions)
{
    explosion.draw(window);
}

window.setView(window.getDefaultView());
drawHUD();

window.display();
    }
}
void Game::startWindow()
{
    window.create(
        sf::VideoMode({900, 600}),
        "Tank Survival Shooter"
    );

    window.setFramerateLimit(60);
    worldView = window.getDefaultView();
}

void Game::loadTextures()
{
    // Player tank (blue)
    if (!playerBodyTexture.loadFromFile("ASSESTS/export_folder/PNG/Default size/tankBody_blue.png"))
        throw std::runtime_error("Failed to load tankBody_blue.png");

    if (!playerTurretTexture.loadFromFile("ASSESTS/export_folder/PNG/Default size/tankBlue_barrel1.png"))
        throw std::runtime_error("Failed to load tankBlue_barrel1.png");

    // Enemy tank (red)
    if (!enemyBodyTexture.loadFromFile("ASSESTS/export_folder/PNG/Default size/tankBody_red.png"))
        throw std::runtime_error("Failed to load tankBody_red.png");

    if (!enemyTurretTexture.loadFromFile("ASSESTS/export_folder/PNG/Default size/tankRed_barrel1.png"))
        throw std::runtime_error("Failed to load tankRed_barrel1.png");

    // Bullets (shared cartridge sprite for both player and enemy shots)
    if (!bulletTexture.loadFromFile("ASSESTS/bullet_clean.png"))
        throw std::runtime_error("Failed to load bullet_clean.png");

    // Explosion animation (5 frames)
    const std::array<const char*, 5> explosionFiles = {
        "explosion1.png", "explosion2.png", "explosion3.png", "explosion4.png", "explosion5.png"
    };

    for (std::size_t index = 0; index < explosionFiles.size(); ++index)
    {
        const std::string path =
            "ASSESTS/export_folder/PNG/Default size/" +
            std::string(explosionFiles[index]);
        if (!explosionTextures[index].loadFromFile(path))
            throw std::runtime_error("Failed to load explosion asset: " + path);
    }

    player.emplace(playerBodyTexture);
    player->setTurretTexture(playerTurretTexture);

    if (!backgroundTexture.loadFromFile(
            "ASSESTS/export_folder/PNG/Default size/tileGrass1.png"))
    {
        throw std::runtime_error("Failed to load the grass background tile");
    }

    backgroundTexture.setRepeated(true);
    background.emplace(backgroundTexture);
    background->setTextureRect(sf::IntRect(
        {0, 0},
        {static_cast<int>(worldWidth), static_cast<int>(worldHeight)}));

    const std::array<const char*, 12> environmentFiles = {
        "tileGrass2.png", "tileGrass_roadEast.png", "tileGrass_roadNorth.png",
        "crateWood.png", "crateMetal.png", "barrelGreen_side.png",
        "barrelRust_side.png", "barricadeMetal.png", "barricadeWood.png",
        "fenceRed.png", "sandbagBrown.png", "oilSpill_large.png"
    };

    for (std::size_t index = 0; index < environmentFiles.size(); ++index)
    {
        const std::string path =
            "ASSESTS/export_folder/PNG/Default size/" +
            std::string(environmentFiles[index]);
        if (!environmentTextures[index].loadFromFile(path))
            throw std::runtime_error("Failed to load environment asset: " + path);
    }

 auto addProp = [this](std::size_t textureIndex,sf::Vector2f position,bool solid = false)
{
    sf::Sprite prop(environmentTextures[textureIndex]);
    prop.setPosition(position);

    if (solid)
    {
        sf::FloatRect bounds = prop.getGlobalBounds();

        obstacles.emplace_back(
            bounds.position,
            bounds.size
        );
    }

    environmentProps.push_back(prop);
};

    // Environment-only decorations: grass variation, roads and cover. No tanks.
    for (float x = 0.f; x < worldWidth; x += 64.f)
        addProp(1, {x, 568.f});
    for (float y = 0.f; y < worldHeight; y += 64.f)
        addProp(2, {868.f, y});

    addProp(0, {200.f, 180.f});
    addProp(0, {1420.f, 820.f});
   addProp(3, {380.f, 330.f}, true);     // Wooden crate
addProp(4, {1300.f, 290.f}, true);    // Metal crate
addProp(5, {510.f, 850.f}, true);     // Green barrel
addProp(6, {1190.f, 720.f}, true);    // Rust barrel
addProp(7, {710.f, 240.f}, true);     // Metal barricade
addProp(8, {1050.f, 900.f}, true);    // Wooden barricade
addProp(9, {270.f, 690.f}, true);     // Fence
addProp(10,{1500.f,470.f}, true);     // Sandbags
    addProp(11, {670.f, 700.f});
}


void Game::loadMusic()
{
    if (!music.openFromFile("ASSESTS/sounds/background.ogg.mp3"))
    {
        (void)music.openFromFile("background.ogg.mp3");
    }

    if (music.getStatus() == sf::Music::Status::Playing || music.getStatus() == sf::Music::Status::Paused)
        return;

    music.setLooping(true);
    music.setVolume(30.f);
    music.play();
}
void Game::initializeGame()
{
    player->setPosition({worldWidth / 2.f, worldHeight / 2.f});

    playerHP = 5;
    kills = 0;
    totalSpawned = 0;
    fireTimer = 0.f;
    gameOver = false;
    gameWon = false;
}

void Game::restartGame()
{
    enemies.clear();
    bullets.clear();
    enemyBullets.clear();
    explosions.clear();
    activeSounds.clear();

    spawnClock.restart();

    initializeGame();
}

void Game::loadFont()
{
    if (!hudFont.openFromFile("ASSESTS/fonts/HUDFont.ttf"))
        throw std::runtime_error("Failed to load ASSESTS/fonts/HUDFont.ttf");
}

void Game::setupHUD()
{
    hpText.emplace(hudFont, "HP: 5", 22);
    hpText->setFillColor(sf::Color::White);
    hpText->setOutlineColor(sf::Color::Black);
    hpText->setOutlineThickness(2.f);
    hpText->setPosition({20.f, 15.f});

    killsText.emplace(hudFont, "Kills: 0 / 5", 22);
    killsText->setFillColor(sf::Color::White);
    killsText->setOutlineColor(sf::Color::Black);
    killsText->setOutlineThickness(2.f);
    killsText->setPosition({20.f, 45.f});

    enemyCountText.emplace(hudFont, "Tanks: 0 / 5", 22);
    enemyCountText->setFillColor(sf::Color::White);
    enemyCountText->setOutlineColor(sf::Color::Black);
    enemyCountText->setOutlineThickness(2.f);
    enemyCountText->setPosition({20.f, 75.f});

    messageText.emplace(hudFont, "", 48);
    messageText->setFillColor(sf::Color::White);
    messageText->setOutlineColor(sf::Color::Black);
    messageText->setOutlineThickness(3.f);
    messageText->setStyle(sf::Text::Bold);
}

void Game::loadSounds()
{
    gunSoundLoaded = gunSoundBuffer.loadFromFile("ASSESTS/sounds/gunshot.wav");
    if (!gunSoundLoaded)
        std::cerr << "[audio] ASSESTS/sounds/gunshot.wav not found - firing will be silent.\n";

    explosionSoundLoaded = explosionSoundBuffer.loadFromFile("ASSESTS/sounds/explosion.wav");
    if (!explosionSoundLoaded)
        std::cerr << "[audio] ASSESTS/sounds/explosion.wav not found - explosions will be silent.\n";
}

void Game::playGunSound()
{
    if (!gunSoundLoaded)
        return;

    auto sound = std::make_unique<sf::Sound>(gunSoundBuffer);
    sound->setVolume(45.f);
    sound->play();
    activeSounds.push_back(std::move(sound));
}

void Game::playExplosionSound()
{
    if (!explosionSoundLoaded)
        return;

    auto sound = std::make_unique<sf::Sound>(explosionSoundBuffer);
    sound->setVolume(70.f);
    sound->play();
    activeSounds.push_back(std::move(sound));
}

void Game::setupMenu()
{
    titleText.emplace(hudFont, "ULTIMATE TANK SHOOTER", 56);
    titleText->setStyle(sf::Text::Bold);
    titleText->setFillColor(sf::Color(255, 200, 60));
    titleText->setOutlineColor(sf::Color::Black);
    titleText->setOutlineThickness(4.f);

    sf::FloatRect titleBounds = titleText->getLocalBounds();
    titleText->setOrigin({titleBounds.size.x / 2.f, titleBounds.size.y / 2.f});
    titleText->setPosition({450.f, 220.f});

    startPromptText.emplace(hudFont, "Press ENTER to start", 26);
    startPromptText->setFillColor(sf::Color::White);
    startPromptText->setOutlineColor(sf::Color::Black);
    startPromptText->setOutlineThickness(2.f);

    sf::FloatRect promptBounds = startPromptText->getLocalBounds();
    startPromptText->setOrigin({promptBounds.size.x / 2.f, promptBounds.size.y / 2.f});
    startPromptText->setPosition({450.f, 330.f});
}

void Game::drawStartScreen(float deltaTime)
{
    menuBlinkTimer += deltaTime;

    sf::Color promptColor = startPromptText->getFillColor();
    float alpha = (std::sin(menuBlinkTimer * 3.f) * 0.5f + 0.5f) * 255.f;
    promptColor.a = static_cast<std::uint8_t>(alpha);
    startPromptText->setFillColor(promptColor);

    window.setView(window.getDefaultView());
    window.clear(sf::Color(20, 40, 20));

    window.draw(*titleText);
    window.draw(*startPromptText);

    window.display();
}

void Game::fireBullet(sf::Vector2f mousePos)
{
    Bullet b(bulletTexture);

    sf::Vector2f center = player->getMuzzlePosition();
    b.shape.setPosition(center);

    sf::Vector2f dir = mousePos - center;

    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (len != 0.f)
        dir /= len;

    b.direction = dir;

    float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159265f;
    b.shape.setRotation(sf::degrees(angle));

    bullets.push_back(b);

    playGunSound();
}

sf::Vector2f Game::findEnemySpawnPosition()
{
    constexpr float minDistanceFromPlayer = 450.f;
    constexpr float minDistanceFromOtherTanks = 110.f;
    constexpr int maxAttempts = 30;

    sf::Vector2f playerPos = player->getPosition();

    sf::Vector2f best{worldWidth / 2.f, worldHeight / 2.f};
    float bestScore = -1.f;

    for (int attempt = 0; attempt < maxAttempts; ++attempt)
    {
        sf::Vector2f pos{xDist(gen), yDist(gen)};

        float dx = pos.x - playerPos.x;
        float dy = pos.y - playerPos.y;
        float distToPlayer = std::sqrt(dx * dx + dy * dy);

        bool tooCloseToOtherTank = false;
        float nearestOther = 1e9f;

        for (const auto& e : enemies)
        {
            if (!e.alive)
                continue;

            float edx = pos.x - e.shape.getPosition().x;
            float edy = pos.y - e.shape.getPosition().y;
            float d = std::sqrt(edx * edx + edy * edy);

            nearestOther = std::min(nearestOther, d);

            if (d < minDistanceFromOtherTanks)
                tooCloseToOtherTank = true;
        }

        if (distToPlayer >= minDistanceFromPlayer && !tooCloseToOtherTank)
            return pos;

        float score = std::min(distToPlayer, nearestOther);
        if (score > bestScore)
        {
            bestScore = score;
            best = pos;
        }
    }

    return best;
}

void Game::spawnExplosion(sf::Vector2f position, float scale)
{
    explosions.emplace_back(explosionTextures, position, scale);
}

void Game::updateHUD()
{
    int aliveCount = 0;
    for (const auto& e : enemies)
        if (e.alive)
            ++aliveCount;

    hpText->setString("HP: " + std::to_string(std::max(0, playerHP)));
    killsText->setString("Kills: " + std::to_string(kills) + " / " + std::to_string(maxEnemies));
    enemyCountText->setString("Tanks: " + std::to_string(aliveCount) + " / " + std::to_string(maxEnemies));

    if (gameWon)
        messageText->setString("YOU WON!\nPress ENTER to play again");
    else if (gameOver)
        messageText->setString("GAME OVER\nPress ENTER to play again");
    else
        messageText->setString("");

    if (gameOver || gameWon)
    {
        messageText->setFillColor(gameWon ? sf::Color::Green : sf::Color::Red);

        sf::FloatRect bounds = messageText->getLocalBounds();
        messageText->setOrigin({bounds.size.x / 2.f, bounds.size.y / 2.f});
        messageText->setPosition({450.f, 300.f});
    }
}
void Game::drawHUD()
{
    window.draw(*hpText);
    window.draw(*killsText);
    window.draw(*enemyCountText);

    if (gameOver || gameWon)
        window.draw(*messageText);
}
