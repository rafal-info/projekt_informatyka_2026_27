#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    const float SZEROKOSC = 800.f;
    const float WYSOKOSC = 600.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    sf::Font m_font;
    sf::Text m_hudText;

    int m_score = 0;
    int m_lives = 3;
    int m_level = 1;
    bool m_isGameOver = false;

    void initLevel(int levelNum);
    void updateHud();

public:
    Game();
    void resetGame();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_isGameOver; }
    int getScore() const { return m_score; }
    int getLives() const { return m_lives; }
    int getLevel() const { return m_level; }

    void setStats(int score, int lives, int level);

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }

    Paletka& getPaletkaRef() { return m_paletka; }
    Pilka& getPilkaRef() { return m_pilka; }
    std::vector<Stone>& getBlokiRef() { return m_bloki; }
};
