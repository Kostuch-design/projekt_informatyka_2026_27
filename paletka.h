#ifndef Paletka_h
#define Paletka_h

#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;

    sf::RectangleShape shape;

public:
    Paletka(float sx, float sy,
            float szer, float wys, float pred);

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);

    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }

    void setPosition(const sf::Vector2f& position) {
        x = position.x;
        y = position.y;

        shape.setPosition({x, y});
    }
};

inline Paletka::Paletka(float sx, float sy,
                       float szer, float wys, float pred) {

    x = sx;
    y = sy;
    szerokosc = szer;
    wysokosc = wys;
    predkosc = pred;

    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2, wysokosc / 2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Cyan);
}

inline void Paletka::moveLeft() {
    x = x - predkosc;
    shape.setPosition({x, y});
}

inline void Paletka::moveRight() {
    x = x + predkosc;
    shape.setPosition({x, y});
}

inline void Paletka::clampToBounds(float width) {

    if (x - szerokosc / 2 < 0) {
        x = szerokosc / 2;
    }

    if (x + szerokosc / 2 > width) {
        x = width - szerokosc / 2;
    }

    shape.setPosition({x, y});
}

inline void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

#endif