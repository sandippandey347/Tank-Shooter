#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <array>
#include <random>
#include <optional>
#include <string>
#include <memory>

#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "EnemyBullet.h"
#include "Obstacle.h"
#include "Explosion.h"

enum class GameState
{
    StartScreen,
    Playing
};

class Game
{
private:
    sf::RenderWindow window;

    GameState state = GameState::StartScreen;

    // Textures
    sf::Texture bulletTexture; 
    sf::Texture backgroundTexture;
    std::array<sf::Texture, 12> environmentTextures;
    std::array<sf::Texture, 5> explosionTextures;

    // Tank textures
    sf::Texture playerBodyTexture;
    sf::Texture playerTurretTexture;

    sf::Texture enemyBodyTexture;
    sf::Texture enemyTurretTexture;

    // Music
    sf::Music music;

    sf::SoundBuffer gunSoundBuffer;
    sf::SoundBuffer explosionSoundBuffer;
    bool gunSoundLoaded = false;
    bool explosionSoundLoaded = false;
    std::vector<std::unique_ptr<sf::Sound>> activeSounds;

    // HUD
    sf::Font hudFont;
    std::optional<sf::Text> hpText;
    std::optional<sf::Text> killsText;
    std::optional<sf::Text> enemyCountText;
    std::optional<sf::Text> messageText;

    // Start screen
    std::optional<sf::Text> titleText;
    std::optional<sf::Text> startPromptText;
    float menuBlinkTimer = 0.f;

    // Background
    std::optional<sf::Sprite> background;
    std::vector<sf::Sprite> environmentProps;
    sf::View worldView;

    // Player
    std::optional<Player> player;

    // Game Objects
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<EnemyBullet> enemyBullets;
    std::vector<Obstacle> obstacles;
    std::vector<Explosion> explosions;

    // Game State
    int playerHP;
    int kills;
    int totalSpawned;   // total enemy tanks spawned so far (out of maxEnemies, ever)

    float fireTimer;

    bool gameOver;
    bool gameWon;

    // Constants
    const float playerSpeed = 300.f;
    const float enemySpeed = 120.f;
    const float worldWidth = 1800.f;
    const float worldHeight = 1200.f;
    const int maxEnemies = 5;       // total enemy tanks that will ever spawn this game
    const float spawnInterval = 10.f;
    const float fireCooldown = 0.25f; // seconds between shots while holding the mouse button

    // Timers
    sf::Clock clock;
    sf::Clock spawnClock;

    // Random
    std::random_device rd;
    std::mt19937 gen;
    std::uniform_real_distribution<float> xDist;
    std::uniform_real_distribution<float> yDist;
    std::uniform_real_distribution<float> shootRandom;

    // Initialization
    void startWindow();
    void loadTextures();
    void loadMusic();
    void loadSounds();
    void loadFont();
    void setupHUD();
    void setupMenu();
    void initializeGame();
    void restartGame();

    // Gameplay helpers
    sf::Vector2f findEnemySpawnPosition();
    void fireBullet(sf::Vector2f mousePos);
    void spawnExplosion(sf::Vector2f position, float scale);
    void playGunSound();
    void playExplosionSound();
    void updateHUD();
    void drawHUD();
    void drawStartScreen(float deltaTime);
public:
    Game();
    ~Game();
    void run();
};
