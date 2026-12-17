#ifndef STONE_H
#define STONE_H
#include <SFML/Graphics.hpp>
#include <array>

class stone : public sf::RectangleShape {
    private:
        int m_punktyZycia;
        bool m_jestZniszczony;
        static const std::array<sf::Color, 4> m_colorLUT;
    
    public:
        stone(sf::Vector2f startPos, sf::Vector2f rozmiar,int L);

        void trafienie();
        void aktualizujKolor();

        bool isDestroyed() const {
            return m_jestZniszczony;
        }

        int getHP() const {
            return m_punktyZycia;
        }

        void draw(sf::RenderTarget &target) const {
            if (m_jestZniszczony == false) {
                target.draw(*this);
            }
        }
};


inline const std::array<sf::Color, 4> stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};


inline stone::stone(sf::Vector2f startPos,
             sf::Vector2f rozmiar,
             int L)

    : m_punktyZycia(L),
      m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);

    this->setOutlineThickness(1.f);
    this->setOutlineColor(sf::Color::White);

    aktualizujKolor();
}

inline void stone::aktualizujKolor() {

    if (m_punktyZycia >= 0 && m_punktyZycia < 4) {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

inline void stone::trafienie()
{
    if (m_jestZniszczony == true) {
        return;
    }

    m_punktyZycia--;

    aktualizujKolor();

    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
    }
}
#endif
