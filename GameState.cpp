#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki,
                        int currentScore, int currentLives, int currentLevel)
{
    paddlePosition = { paletka.getX(), paletka.getY() };
    ballPosition = { pilka.getX(), pilka.getY() };
    ballVelocity = { pilka.getVx(), pilka.getVy() };
    score = currentScore;
    lives = currentLives;
    level = currentLevel;

    blocks.clear();
    for (const auto& blok : bloki) {
        if (!blok.isDestroyed()) {
            sf::Vector2f pos = blok.getPosition();
            blocks.push_back({ pos.x, pos.y, blok.getHP() });
        }
    }
}

bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << blocks.size() << "\n";

    for (const auto& block : blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file << score << " " << lives << " " << level << "\n";
    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    if (!(file >> paddlePosition.x >> paddlePosition.y)) return false;
    if (!(file >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y)) return false;

    int blocksCount;
    if (!(file >> blocksCount)) return false;

    blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        if (!(file >> x >> y >> hp)) return false;
        blocks.push_back({ x, y, hp });
    }

    if (!(file >> score >> lives >> level)) {
        score = 0;
        lives = 3;
        level = 1;
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones,
                      int& outScore, int& outLives, int& outLevel)
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);
    outScore = score;
    outLives = lives;
    outLevel = level;

    stones.clear();
    const int ILOSC_KOLUMN = 6;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (800.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);

    for (const auto& data : blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}
