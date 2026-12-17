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

    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<stone> m_bloki;
    
    GameState m_zapisanyStan;

    int m_licznikKlatek = 0;

    void processEvents();
    void update(sf::Time dt);
    void render();

public:

    Game();
    void run();
};

#endif