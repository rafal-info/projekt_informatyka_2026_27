#include "Tests.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"
#include <cassert>
#include <cmath>
#include <iostream>

static void testPaletka()
{
    Paletka p(400.f, 550.f, 100.f, 20.f, 10.f);
    p.moveLeft();
    assert(p.getX() == 390.f);

    p.setPosition({ 10.f, 550.f });
    p.clampToBounds(800.f);
    assert(p.getX() == 50.f);

    p.setPosition({ 790.f, 550.f });
    p.clampToBounds(800.f);
    assert(p.getX() == 750.f);
}

static void testPilka()
{
    Pilka b(400.f, 300.f, 4.f, -3.f, 8.f);
    b.move();
    assert(b.getX() == 404.f && b.getY() == 297.f);

    b.reset({ 5.f, 100.f }, { -4.f, 3.f });
    b.collideWalls(800.f, 600.f);
    assert(b.getVx() > 0.f && b.getX() == 8.f);

    Paletka p(400.f, 550.f, 100.f, 20.f, 10.f);
    b.reset({ 400.f, 535.f }, { 0.f, 5.f });
    bool hit = b.collidePaddle(p);
    assert(hit && b.getVy() < 0.f);
}

static void testStone()
{
    Stone s({ 0.f, 0.f }, { 50.f, 20.f }, 2);
    assert(!s.isDestroyed() && s.getHP() == 2);

    s.trafienie();
    assert(!s.isDestroyed() && s.getHP() == 1);

    s.trafienie();
    assert(s.isDestroyed() && s.getHP() == 0);
}

static void testGameState()
{
    Paletka p(250.f, 550.f, 100.f, 20.f, 8.f);
    Pilka b(300.f, 200.f, 3.f, -4.f, 8.f);
    std::vector<Stone> stones;
    stones.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 25.f), 3);

    GameState gs;
    gs.capture(p, b, stones, 150, 2, 2);
    assert(gs.saveToFile("test_zapis.txt"));

    GameState loaded;
    assert(loaded.loadFromFile("test_zapis.txt"));
    assert(loaded.getScore() == 150);
    assert(loaded.getLives() == 2);
    assert(loaded.getLevel() == 2);
    assert(loaded.getBlocks().size() == 1);
    assert(std::abs(loaded.getPaddlePosition().x - 250.f) < 0.01f);
}

void runAllTests()
{
    testPaletka();
    testPilka();
    testStone();
    testGameState();
    std::cout << "[TESTY] Wszystkie testy jednostkowe zakonczone sukcesem!\n";
}
