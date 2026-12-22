#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class ScoreManager {
private:
    std::string m_filename;
    std::vector<int> m_topScores;
    sf::Font m_font;
    sf::Text m_titleText;
    sf::Text m_infoText;
    std::vector<sf::Text> m_scoreTexts;

    void rebuildTexts(float width);

public:
    ScoreManager(const std::string& filename, float width);

    void loadScores();
    void saveScores() const;
    void addScore(int score, float width);
    void draw(sf::RenderTarget& target) const;

    const std::vector<int>& getTopScores() const { return m_topScores; }
};
