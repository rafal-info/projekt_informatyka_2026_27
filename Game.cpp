#include "Game.h"
#include <iostream>
#include <string>
#include <algorithm>

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, -3.f, 8.f),
      m_hudText(m_font)
{
    if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Blad ladowania czcionki w Game!\n";
    }
    m_hudText.setCharacterSize(20);
    m_hudText.setFillColor(sf::Color::White);
    m_hudText.setPosition({ 15.f, 10.f });

    resetGame();
}

void Game::resetGame()
{
    m_score = 0;
    m_lives = 3;
    m_level = 1;
    m_isGameOver = false;
    m_paletka.setPosition({ 400.f, 550.f });
    initLevel(m_level);
    updateHud();
}

void Game::initLevel(int levelNum)
{
    m_bloki.clear();
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = std::min(8, 5 + levelNum);
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    float speedBoost = 1.f + (levelNum - 1) * 0.15f;
    m_pilka.reset({ 400.f, 350.f }, { 4.f * speedBoost, -3.f * speedBoost });
}

void Game::setStats(int score, int lives, int level)
{
    m_score = score;
    m_lives = lives;
    m_level = level;
    m_isGameOver = (m_lives <= 0);
    updateHud();
}

void Game::updateHud()
{
    m_hudText.setString(
        "Punkty: " + std::to_string(m_score) +
        "   |   Zycia: " + std::to_string(m_lives) +
        "   |   Poziom: " + std::to_string(m_level) +
        "   [F5: Zapisz | ESC: Menu]"
    );
}

void Game::update(sf::Time dt)
{
    if (m_isGameOver) return;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(SZEROKOSC);

    m_pilka.move();
    m_pilka.collideWalls(SZEROKOSC, WYSOKOSC);
    m_pilka.collidePaddle(m_paletka);

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            sf::Vector2f bPos = blok.getPosition();
            sf::Vector2f bSize = blok.getSize();
            float px = m_pilka.getX();
            float py = m_pilka.getY();
            float r = m_pilka.getRadius();

            if (px + r >= bPos.x && px - r <= bPos.x + bSize.x &&
                py + r >= bPos.y && py - r <= bPos.y + bSize.y) {
                blok.trafienie();
                m_pilka.bounceY();
                m_score += blok.isDestroyed() ? 50 : 10;
                updateHud();
                break;
            }
        }
    }

    for (auto it = m_bloki.begin(); it != m_bloki.end(); ) {
        if (it->isDestroyed()) {
            it = m_bloki.erase(it);
        } else {
            ++it;
        }
    }

    if (m_bloki.empty()) {
        m_level++;
        m_score += 200;
        initLevel(m_level);
        updateHud();
    }

    if (m_pilka.getY() - m_pilka.getRadius() > WYSOKOSC) {
        m_lives--;
        updateHud();
        if (m_lives <= 0) {
            m_isGameOver = true;
        } else {
            m_paletka.setPosition({ 400.f, 550.f });
            m_pilka.reset({ 400.f, 350.f }, { 4.f, -3.f });
        }
    }
}

void Game::render(sf::RenderTarget& target)
{
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
    target.draw(m_hudText);
}
