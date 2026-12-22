#pragma once
#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "Game.h"
#include "ScoreManager.h"

enum class AppState { Menu, Playing, Scores, GameOver, Exiting };

class App {
private:
    sf::RenderWindow m_window;
    Menu m_menu;
    Game m_game;
    ScoreManager m_scoreManager;
    AppState m_currentState;

    sf::Font m_font;
    sf::Text m_gameOverText;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:
    App();
    void run();
};
