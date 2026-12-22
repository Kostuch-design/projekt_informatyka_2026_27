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

    inline static const int ILOSC_KOLUMN = 6;
    inline static const int ILOSC_WIERSZY = 7;

    inline static const float ROZMIAR_BLOKU_Y = 25.f;

    inline static const float ROZMIAR_BLOKU_X =
        (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    inline static const int PUNKTY_ZA_BLOK = 10;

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

    bool isGameWon() const {
        return m_bloki.empty();
    }

    int getWynik() const {
        return (ILOSC_KOLUMN * ILOSC_WIERSZY - static_cast<int>(m_bloki.size())) * PUNKTY_ZA_BLOK;
    }

    void captureState();
    bool saveGame(const std::string& filename);
    bool loadGame(const std::string& filename);
};

#endif