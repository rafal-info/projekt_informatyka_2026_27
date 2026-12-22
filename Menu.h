#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
private:
    int m_selectedItemIndex;
    sf::Font m_font;
    std::vector<sf::Text> m_menuItems;

public:
    Menu(float width, float height);
    void draw(sf::RenderTarget& target);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return m_selectedItemIndex; }
};
