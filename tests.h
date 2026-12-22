#ifndef TESTS_H
#define TESTS_H
#include <iostream>
#include <vector>
#include "stone.h"
#include "paletka.h"
#include "pilka.h"
#include "gamestate.h"
#include "wyniki.h"

class Tests {
public:
    bool testStone();
    bool testStoneDestroyed();
    bool testPaletka();
    bool testPaletkaBounds();
    bool testPilka();
    bool testBounce();
    bool testGameState();
    bool testWyniki();
    bool testWynikiFile();
};

inline bool Tests::testStone()
{
    stone blok({0.f, 0.f}, {100.f, 25.f}, 3);

    blok.trafienie();

    if (blok.getHP() == 2) {
        std::cout << "TEST OK - trafienie bloku" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - trafienie bloku" << std::endl;
        return false;
    }
}

inline bool Tests::testStoneDestroyed()
{
    stone blok({0.f, 0.f}, {100.f, 25.f}, 3);

    blok.trafienie();
    blok.trafienie();
    blok.trafienie();

    if (blok.getHP() == 0 && blok.isDestroyed()) {
        std::cout << "TEST OK - zniszczenie bloku" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - zniszczenie bloku" << std::endl;
        return false;
    }
}

inline bool Tests::testPaletka()
{
    Paletka paletka(320.f, 440.f, 100.f, 20.f, 8.f);

    paletka.moveLeft();

    if (paletka.getX() != 312.f) {
        std::cout << "TEST FAILED - ruch w lewo" << std::endl;
        return false;
    }

    paletka.moveRight();

    if (paletka.getX() != 320.f) {
        std::cout << "TEST FAILED - ruch w prawo" << std::endl;
        return false;
    }

    std::cout << "TEST OK - ruch paletki" << std::endl;
    return true;
}

inline bool Tests::testPaletkaBounds()
{
    Paletka paletka(0.f, 440.f, 100.f, 20.f, 8.f);

    paletka.clampToBounds(640.f);

    if (paletka.getX() != 50.f) {
        std::cout << "TEST FAILED - lewa krawedz" << std::endl;
        return false;
    }

    paletka.setPosition({640.f, 440.f});

    paletka.clampToBounds(640.f);

    if (paletka.getX() != 590.f) {
        std::cout << "TEST FAILED - prawa krawedz" << std::endl;
        return false;
    }

    std::cout << "TEST OK - granice paletki" << std::endl;
    return true;
}

inline bool Tests::testPilka()
{
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    pilka.move();

    if (pilka.getX() == 324.f && pilka.getY() == 303.f) {
        std::cout << "TEST OK - ruch pilki" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - ruch pilki" << std::endl;
        return false;
    }
}

inline bool Tests::testBounce()
{
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    pilka.bounceX();

    if (pilka.getVx() != -4.f || pilka.getVy() != 3.f) {
        std::cout << "TEST FAILED - odbicie w osi X" << std::endl;
        return false;
    }

    pilka.bounceY();

    if (pilka.getVx() != -4.f || pilka.getVy() != -3.f) {
        std::cout << "TEST FAILED - odbicie w osi Y" << std::endl;
        return false;
    }

    std::cout << "TEST OK - odbicie pilki" << std::endl;
    return true;
}

inline bool Tests::testGameState()
{
    Paletka paletka(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    std::vector<stone> bloki;

    bloki.emplace_back(
        sf::Vector2f(0.f, 50.f),
        sf::Vector2f(100.f, 25.f),
        3
    );

    GameState stan;

    stan.capture(paletka, pilka, bloki);

    if (!stan.saveToFile("test_zapis.txt")) {
        std::cout << "TEST FAILED - zapis stanu gry" << std::endl;
        return false;
    }

    paletka.moveLeft();
    pilka.move();
    bloki.clear();

    GameState odczytanyStan;

    if (!odczytanyStan.loadFromFile("test_zapis.txt")) {
        std::cout << "TEST FAILED - odczyt stanu gry" << std::endl;
        return false;
    }

    odczytanyStan.apply(
        paletka,
        pilka,
        bloki,
        sf::Vector2f(100.f, 25.f)
    );

    if (paletka.getX() == 320.f &&
        paletka.getY() == 440.f &&
        pilka.getX() == 320.f &&
        pilka.getY() == 300.f &&
        pilka.getVx() == 4.f &&
        pilka.getVy() == 3.f &&
        bloki.size() == 1 &&
        bloki[0].getPosition().x == 0.f &&
        bloki[0].getPosition().y == 50.f &&
        bloki[0].getHP() == 3) {

        std::cout << "TEST OK - zapis i odczyt stanu gry" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - odtworzenie stanu gry" << std::endl;
        return false;
    }
}

inline bool Tests::testWyniki()
{
    Wyniki wyniki;

    wyniki.dodajWynik(100);
    wyniki.dodajWynik(300);
    wyniki.dodajWynik(200);
    wyniki.dodajWynik(50);
    wyniki.dodajWynik(420);
    wyniki.dodajWynik(250);

    if (wyniki.getIloscWynikow() == 5 &&
        wyniki.getWynik(0) == 420 &&
        wyniki.getWynik(1) == 300 &&
        wyniki.getWynik(2) == 250 &&
        wyniki.getWynik(3) == 200 &&
        wyniki.getWynik(4) == 100) {

        std::cout << "TEST OK - ranking wynikow" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - ranking wynikow" << std::endl;
        return false;
    }
}

inline bool Tests::testWynikiFile()
{
    Wyniki wyniki;

    wyniki.dodajWynik(100);
    wyniki.dodajWynik(300);
    wyniki.dodajWynik(200);
    wyniki.dodajWynik(420);
    wyniki.dodajWynik(250);

    if (!wyniki.saveToFile("test_wyniki.txt")) {
        std::cout << "TEST FAILED - zapis wynikow" << std::endl;
        return false;
    }

    Wyniki odczytaneWyniki;

    if (!odczytaneWyniki.loadFromFile("test_wyniki.txt")) {
        std::cout << "TEST FAILED - odczyt wynikow" << std::endl;
        return false;
    }

    if (odczytaneWyniki.getIloscWynikow() == 5 &&
        odczytaneWyniki.getWynik(0) == 420 &&
        odczytaneWyniki.getWynik(1) == 300 &&
        odczytaneWyniki.getWynik(2) == 250 &&
        odczytaneWyniki.getWynik(3) == 200 &&
        odczytaneWyniki.getWynik(4) == 100) {

        std::cout << "TEST OK - zapis i odczyt wynikow" << std::endl;
        return true;
    }
    else {
        std::cout << "TEST FAILED - odtworzenie wynikow" << std::endl;
        return false;
    }
}




#endif