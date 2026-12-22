#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int score = 0;
    int lives = 3;
    int level = 1;

public:
    GameState() = default;

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki,
                 int currentScore = 0, int currentLives = 3, int currentLevel = 1);
    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones,
               int& outScore, int& outLives, int& outLevel);

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
    int getLevel() const { return level; }
};
