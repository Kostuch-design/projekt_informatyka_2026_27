#ifndef GAME_H
#define GAME_H
#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"
#include "gamestate.h"


class Game
{
private:

    inline static const float WIDTH = 640.f;
    inline static const float HEIGHT = 480.f;
    
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<stone> m_bloki;

    GameState m_zapisanyStan;

    int m_licznikKlatek = 0;

   

public:

    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const {
    return m_pilka.getY() - m_pilka.getRadius() > HEIGHT;
    }
};

#endif