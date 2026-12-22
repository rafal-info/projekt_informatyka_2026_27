#include "App.h"
#include "GameState.h"
#include <iostream>
#include <string>

App::App()
    : m_window(sf::VideoMode({800, 600}), "Arkanoid"),
      m_menu(800.f, 600.f),
      m_scoreManager("wyniki.txt", 800.f),
      m_currentState(AppState::Menu),
      m_gameOverText(m_font)
{
    m_window.setFramerateLimit(60);

    if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Blad ladowania czcionki w App!\n";
    }
    m_gameOverText.setCharacterSize(32);
    m_gameOverText.setFillColor(sf::Color::Red);
}

void App::run()
{
    sf::Clock deltaClock;
    while (m_window.isOpen())
    {
        sf::Time dt = deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void App::processEvents()
{
    while (const auto event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (m_currentState == AppState::Menu)
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up) m_menu.moveUp();
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) m_menu.moveDown();
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                {
                    if (m_menu.getSelectedItem() == 0) {
                        m_game.resetGame();
                        m_currentState = AppState::Playing;
                    } else if (m_menu.getSelectedItem() == 1) {
                        GameState state;
                        if (state.loadFromFile("zapis.txt")) {
                            int sc = 0, lv = 3, lvl = 1;
                            state.apply(m_game.getPaletkaRef(), m_game.getPilkaRef(), m_game.getBlokiRef(), sc, lv, lvl);
                            m_game.setStats(sc, lv, lvl);
                            m_currentState = AppState::Playing;
                        } else {
                            std::cout << "Blad wczytywania pliku zapis.txt!\n";
                        }
                    } else if (m_menu.getSelectedItem() == 2) {
                        m_scoreManager.loadScores();
                        m_currentState = AppState::Scores;
                    } else if (m_menu.getSelectedItem() == 3) {
                        m_currentState = AppState::Exiting;
                    }
                }
            }
            else if (m_currentState == AppState::Playing)
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                    m_currentState = AppState::Menu;
                } else if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                    GameState state;
                    state.capture(m_game.getPaletka(), m_game.getPilka(), m_game.getBloki(),
                                  m_game.getScore(), m_game.getLives(), m_game.getLevel());
                    if (state.saveToFile("zapis.txt")) {
                        std::cout << "Gra zapisana!\n";
                    }
                }
            }
            else if (m_currentState == AppState::Scores || m_currentState == AppState::GameOver)
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                    keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                    m_currentState = AppState::Menu;
                }
            }
        }
    }
}

void App::update(sf::Time dt)
{
    if (m_currentState == AppState::Playing)
    {
        m_game.update(dt);
        if (m_game.isGameOver()) {
            m_scoreManager.addScore(m_game.getScore(), 800.f);
            m_gameOverText.setString(
                "KONIEC GRY!\nTwoj wynik: " + std::to_string(m_game.getScore()) +
                " pkt\n\nNacisnij ENTER, aby wrocic do menu"
            );
            sf::FloatRect b = m_gameOverText.getLocalBounds();
            m_gameOverText.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
            m_gameOverText.setPosition({ 400.f, 300.f });
            m_currentState = AppState::GameOver;
        }
    }
    else if (m_currentState == AppState::Exiting) {
        m_window.close();
    }
}

void App::render()
{
    m_window.clear(sf::Color(20, 20, 30));

    if (m_currentState == AppState::Menu) m_menu.draw(m_window);
    else if (m_currentState == AppState::Playing) m_game.render(m_window);
    else if (m_currentState == AppState::Scores) m_scoreManager.draw(m_window);
    else if (m_currentState == AppState::GameOver) m_window.draw(m_gameOverText);

    m_window.display();
}
