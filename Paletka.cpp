#include "Paletka.h"

Paletka::Paletka(float startx, float starty, float szer, float wys, float pr)
    : x(startx), y(starty), szerokosc(szer), wysokosc(wys), predkosc(pr)
{
    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Green);
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = pos.x;
    y = pos.y;
    shape.setPosition({x, y});
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {
    if (x - szerokosc / 2.f < 0.f) {
        x = szerokosc / 2.f;
    }
    if (x + szerokosc / 2.f > width) {
        x = width - szerokosc / 2.f;
    }
    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
