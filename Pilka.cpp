#include "Pilka.h"
#include <cmath>
#include <algorithm>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : x(startX), y(startY), vx(startVx), vy(startVy), radius(r)
{
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = pos.x;
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x, y});
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({x, y});
}

void Pilka::bounceX() { vx = -vx; }
void Pilka::bounceY() { vy = -vy; }

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0.f) {
        bounceX();
        x = radius;
        shape.setPosition({x, y});
    } else if (x + radius >= width) {
        bounceX();
        x = width - radius;
        shape.setPosition({x, y});
    }

    if (y - radius <= 0.f) {
        bounceY();
        y = radius;
        shape.setPosition({x, y});
    }
}

bool Pilka::collidePaddle(const Paletka& p) {
    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    if (x >= palX - palW / 2.f && x <= palX + palW / 2.f) {
        if ((y + radius) >= (palY - palH / 2.f) && (y - radius) < (palY - palH / 2.f)) {
            float speed = std::sqrt(vx * vx + vy * vy);
            float hitOffset = (x - palX) / (palW / 2.f);
            vx = hitOffset * (speed * 0.85f);
            vy = -std::sqrt(std::max(1.f, speed * speed - vx * vx));

            y = (palY - palH / 2.f) - radius;
            shape.setPosition({x, y});
            return true;
        }
    }
    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
