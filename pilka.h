#ifndef PILKA_H
#define PILKA_H
#include <SFML/Graphics.hpp>
#include <cmath>
#include "paletka.h"
#include "stone.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;


public:
    Pilka(float sx, float sy, float svx, float svy, float sr);

    void move();
    void bounceX();
    void bounceY();

    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    bool collideStone(const stone& blok);

    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    void reset(const sf::Vector2f& position, const sf::Vector2f& velocity) {
        x = position.x;
        y = position.y;

        vx = velocity.x;
        vy = velocity.y;

        shape.setPosition({x, y});
    }

};

inline Pilka::Pilka(float sx, float sy, float svx, float svy, float sr) {

    x = sx;
    y = sy;
    vx = svx;
    vy = svy;
    radius = sr;

    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
    
}

inline void Pilka::move() {
    x = x + vx;
    y = y + vy;

    shape.setPosition({x, y});
}

inline void Pilka::bounceX() {
    vx = -vx;
}

inline void Pilka::bounceY() {
    vy = -vy;
}


inline void Pilka::collideWalls(float width, float height) {

    if (x - radius <= 0) {
        bounceX();
        x = radius;
    }

    if (x + radius >= width) {
        bounceX();
        x = width - radius;
    }

    if (y - radius <= 0) {
        bounceY();
        y = radius;
    }

    shape.setPosition({x, y});
}


inline void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}


inline bool Pilka::collidePaddle(const Paletka& p) {

    float palX = p.getX();
    float palY = p.getY();
    float palW = p.getSzerokosc();
    float palH = p.getWysokosc();

    float top = palY - palH / 2;

    if (vy > 0 &&
        x >= palX - palW / 2 &&
        x <= palX + palW / 2 &&
        y + radius >= top &&
        y - radius < top) {

        vy = -std::abs(vy);
        y = top - radius;

        shape.setPosition({x, y});

        return true;
    }

    return false;
}

inline bool Pilka::collideStone(const stone& blok)
{
    if (blok.isDestroyed()) {
        return false;
    }

    float blokX = blok.getPosition().x;
    float blokY = blok.getPosition().y;
    float blokW = blok.getSize().x;
    float blokH = blok.getSize().y;

    if (x + radius > blokX &&
        x - radius < blokX + blokW &&
        y + radius > blokY &&
        y - radius < blokY + blokH) {

        if (x < blokX) {
            bounceX();
            x = blokX - radius;
        }
        else if (x > blokX + blokW) {
            bounceX();
            x = blokX + blokW + radius;
        }
        else if (y < blokY + blokH / 2) {
            bounceY();
            y = blokY - radius;
        }
        else {
            bounceY();
            y = blokY + blokH + radius;
        }

        shape.setPosition({x, y});

        return true;
    }

    return false;
}


#endif