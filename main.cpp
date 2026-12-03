#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"



int main() {

    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    
    sf::RenderWindow window(
        sf::VideoMode({640u, 480u}),
        "Arkanoid"
    );

    window.setFramerateLimit(60);

    
    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    std::vector<stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;

    const float ROZMIAR_BLOKU_Y = 25.f;

    const float ROZMIAR_BLOKU_X =(WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++){
        for (int x = 0; x < ILOSC_KOLUMN; x++){
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int zycie = 0;

            if (y == 0)
                zycie = 3;

            if (y >= 1)
                zycie = 2;

            if (y >= 3)
                zycie = 1;

            bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                zycie
            );
        }
    }


    int licznikKlatek = 0;

   
    while (window.isOpen()) {

        
        while (const auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (!window.isOpen()) {
            break;
        }

        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            
            pal.moveLeft();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            
            pal.moveRight();
        }

        pal.clampToBounds(WIDTH);

        
        pilka.move();

       
        pilka.collideWalls(WIDTH, HEIGHT);

        
        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        
        licznikKlatek++;

        
        if (licznikKlatek % 10 == 0) {
            std::cout << "x=" << pilka.getX()
                      << " y=" << pilka.getY()
                      << " vx=" << pilka.getVx()
                      << " vy=" << pilka.getVy()
                      << std::endl;
        }

        
        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
            break;
        }

        
        window.clear(sf::Color(20, 20, 30));
        for (int i = 0; i < bloki.size(); i++) {
            bloki[i].draw(window);
        }

        pal.draw(window);
        pilka.draw(window);

        window.display();
    }

    return 0;
}

