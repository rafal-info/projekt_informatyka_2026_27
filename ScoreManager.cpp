#include "ScoreManager.h"
#include <fstream>
#include <algorithm>
#include <iostream>

ScoreManager::ScoreManager(const std::string& filename, float width)
    : m_filename(filename), m_titleText(m_font), m_infoText(m_font)
{
    if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Blad ladowania czcionki w ScoreManager!\n";
    }

    m_titleText.setString("NAJLEPSZE WYNIKI (TOP 5)");
    m_titleText.setCharacterSize(34);
    m_titleText.setFillColor(sf::Color::Yellow);
    sf::FloatRect tb = m_titleText.getLocalBounds();
    m_titleText.setOrigin({ tb.size.x / 2.f, tb.size.y / 2.f });
    m_titleText.setPosition({ width / 2.f, 80.f });

    m_infoText.setString("Nacisnij ESC, aby wrocic do menu");
    m_infoText.setCharacterSize(22);
    m_infoText.setFillColor(sf::Color(180, 180, 180));
    sf::FloatRect ib = m_infoText.getLocalBounds();
    m_infoText.setOrigin({ ib.size.x / 2.f, ib.size.y / 2.f });
    m_infoText.setPosition({ width / 2.f, 520.f });

    loadScores();
    rebuildTexts(width);
}

void ScoreManager::loadScores()
{
    m_topScores.clear();
    std::ifstream file(m_filename);
    if (!file.is_open()) return;

    int val;
    while (file >> val) {
        m_topScores.push_back(val);
    }
    file.close();

    std::sort(m_topScores.begin(), m_topScores.end(), std::greater<int>());
    if (m_topScores.size() > 5) {
        m_topScores.resize(5);
    }
}

void ScoreManager::saveScores() const
{
    std::ofstream file(m_filename);
    if (!file.is_open()) return;

    for (int s : m_topScores) {
        file << s << "\n";
    }
    file.close();
}

void ScoreManager::addScore(int score, float width)
{
    if (score <= 0) return;

    m_topScores.push_back(score);
    std::sort(m_topScores.begin(), m_topScores.end(), std::greater<int>());
    if (m_topScores.size() > 5) {
        m_topScores.resize(5);
    }
    saveScores();
    rebuildTexts(width);
}

void ScoreManager::rebuildTexts(float width)
{
    m_scoreTexts.clear();
    if (m_topScores.empty()) {
        sf::Text emptyTxt(m_font);
        emptyTxt.setString("Brak zapisanych wynikow");
        emptyTxt.setCharacterSize(28);
        emptyTxt.setFillColor(sf::Color::White);
        sf::FloatRect b = emptyTxt.getLocalBounds();
        emptyTxt.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
        emptyTxt.setPosition({ width / 2.f, 220.f });
        m_scoreTexts.push_back(emptyTxt);
        return;
    }

    for (size_t i = 0; i < m_topScores.size(); ++i) {
        sf::Text row(m_font);
        row.setString(std::to_string(i + 1) + ". " + std::to_string(m_topScores[i]) + " pkt");
        row.setCharacterSize(30);
        row.setFillColor(i == 0 ? sf::Color::Green : sf::Color::White);
        sf::FloatRect b = row.getLocalBounds();
        row.setOrigin({ b.size.x / 2.f, b.size.y / 2.f });
        row.setPosition({ width / 2.f, 170.f + static_cast<float>(i) * 55.f });
        m_scoreTexts.push_back(row);
    }
}

void ScoreManager::draw(sf::RenderTarget& target) const
{
    target.draw(m_titleText);
    for (const auto& txt : m_scoreTexts) {
        target.draw(txt);
    }
    target.draw(m_infoText);
}
