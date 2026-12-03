#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <array>
#include <vector>


class stone : public sf::RectangleShape {
    private:
        int m_punktyZycia;
        bool m_jestZniszczony;
        static const std::array<sf::Color, 4> m_colorLUT;
    
    public:
        stone(sf::Vector2f startPos, sf::Vector2f rozmiar,int L);

        void trafienie();
        void aktualizujKolor();

        bool isDestroyed() const;

        void stone::draw(sf::RenderTarget &target) const {
            if (m_jestZniszczony == false) {
                target.draw(*this);
            }
    }
};

const std::array<sf::Color, 4> stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};



stone::stone(sf::Vector2f startPos,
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

void stone::aktualizujKolor() {

    if (m_punktyZycia >= 0 && m_punktyZycia < 4) {

        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

void stone::draw(sf::RenderTarget& target) const {

    if (m_jestZniszczony == false) {
        target.draw(*this);
    }
}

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
};


Paletka::Paletka(float sx, float sy, float szer, float wys, float pred) {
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

void Paletka::moveLeft() {
    x = x - predkosc;
    shape.setPosition({x, y});
}

void Paletka::moveRight() {
    x = x + predkosc;
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width) {

    if (x - szerokosc / 2 < 0) {
        x = szerokosc / 2;
    }

    if (x + szerokosc / 2 > width) {
        x = width - szerokosc / 2;
    }

    shape.setPosition({x, y});
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}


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

    void draw(sf::RenderTarget& target);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};

Pilka::Pilka(float sx, float sy, float svx, float svy, float sr) {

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

void Pilka::move() {
    x = x + vx;
    y = y + vy;

    shape.setPosition({x, y});
}

void Pilka::bounceX() {
    vx = -vx;
}

void Pilka::bounceY() {
    vy = -vy;
}


void Pilka::collideWalls(float width, float height) {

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


void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}


bool Pilka::collidePaddle(const Paletka& p) {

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
            window.draw(bloki[i]);
        }

        pal.draw(window);
        pilka.draw(window);

        window.display();
    }

    return 0;
}

