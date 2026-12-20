#include "game.h"
#include <iostream>

Game::Game():
    m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(320.f, 300.f, 4.f, 3.f, 8.f)
{
    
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
    }

}

void Game::render(sf::RenderTarget& target)
{
    for (int i = 0; i < m_bloki.size(); i++) {
        m_bloki[i].draw(target);
    }

    m_paletka.draw(target);
    m_pilka.draw(target);
}

void Game::captureState()
{
    m_zapisanyStan.capture(m_paletka, m_pilka, m_bloki);
}

bool Game::saveGame(const std::string& filename)
{
    GameState stan;
    stan.capture(m_paletka, m_pilka, m_bloki);

    return stan.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename)
{
    GameState stan;

    if (!stan.loadFromFile(filename))
        return false;

    stan.apply(
        m_paletka,
        m_pilka,
        m_bloki,
        sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y)
    );

    return true;
}