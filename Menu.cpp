#include "Menu.h"
#include <iostream>

Menu::Menu(float width, float height) : m_selectedItemIndex(0)
{
    if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Blad ladowania czcionki!\n";
    }

    std::vector<std::string> labels = { "Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie" };

    for (size_t i = 0; i < labels.size(); ++i) {
        sf::Text text(m_font);
        text.setString(labels[i]);
        text.setCharacterSize(36);
        text.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);

        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin({ bounds.size.x / 2.f, bounds.size.y / 2.f });
        text.setPosition({ width / 2.f, height / (labels.size() + 1) * (i + 1) });

        m_menuItems.push_back(text);
    }
}

void Menu::draw(sf::RenderTarget& target)
{
    for (const auto& item : m_menuItems) {
        target.draw(item);
    }
}

void Menu::moveUp()
{
    if (m_selectedItemIndex - 1 >= 0) {
        m_menuItems[m_selectedItemIndex].setFillColor(sf::Color::White);
        m_selectedItemIndex--;
        m_menuItems[m_selectedItemIndex].setFillColor(sf::Color::Yellow);
    }
}

void Menu::moveDown()
{
    if (m_selectedItemIndex + 1 < static_cast<int>(m_menuItems.size())) {
        m_menuItems[m_selectedItemIndex].setFillColor(sf::Color::White);
        m_selectedItemIndex++;
        m_menuItems[m_selectedItemIndex].setFillColor(sf::Color::Yellow);
    }
}
