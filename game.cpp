#include "game.h"
#include <iostream>

Game::Game():
    m_window(sf::VideoMode({640u, 480u}), "Arkanoid"),
    m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    m_window.setFramerateLimit(60);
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

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                zycie
            );
        }
    }
}


void Game::run()
{
    m_deltaClock.restart();

    while (m_window.isOpen()) {

        sf::Time dt = m_deltaClock.restart();

        processEvents();

        if (!m_window.isOpen()) {
            break;
        }

        update(dt);

        if (!m_window.isOpen()) {
            break;
        }

        render();
    }
}


void Game::processEvents()
{
    while (const auto event = m_window.pollEvent()) {

        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {

            if (key->code == sf::Keyboard::Key::P) {

                m_zapisanyStan.capture(m_paletka, m_pilka, m_bloki);

                std::cout << "Stan gry zapisany w pamieci!" << std::endl;
            }

            if (key->code == sf::Keyboard::Key::F5) {
                GameState stan;
                stan.capture(m_paletka, m_pilka, m_bloki);

                if (stan.saveToFile("zapis.txt")) {
                    std::cout << "Gra zapisana!" << std::endl;
                }
            }
        }
    }
}

void Game::update(sf::Time dt)
{
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            
            m_paletka.moveRight();
        }
    m_paletka.clampToBounds(WIDTH);

        
    m_pilka.move();

       
    m_pilka.collideWalls(WIDTH, HEIGHT);

        
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (int i = 0; i < m_bloki.size(); i++) {

    if (m_pilka.collideStone(m_bloki[i])) {
        m_bloki[i].trafienie();

        std::cout << "HIT STONE\n";

        break;
        }
    }
    
    for (int i = 0; i < m_bloki.size(); i++) {

    if (m_bloki[i].isDestroyed()) {
        m_bloki.erase(m_bloki.begin() + i);
        i--;
        }
    }

        
    m_licznikKlatek++;

        
    if (m_licznikKlatek % 10 == 0) {
        std::cout << "x=" << m_pilka.getX()
                  << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx()
                  << " vy=" << m_pilka.getVy()
                  << std::endl;
    }

        
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_window.close();
    }

}

void Game::render()
{
    m_window.clear(sf::Color(20, 20, 30));

    for (int i = 0; i < m_bloki.size(); i++) {
        m_bloki[i].draw(m_window);
    }

    m_paletka.draw(m_window);
    m_pilka.draw(m_window);

    m_window.display();
}

