#ifndef WYNIKI_H
#define WYNIKI_H

#include <fstream>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

class Wyniki {
private:

    inline static const int MAX_WYNIKOW = 5;

    std::vector<int> m_wyniki;

public:

    void dodajWynik(int wynik);

    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);

    void draw(sf::RenderTarget& target, const sf::Font& font);

    int getIloscWynikow() const {
        return static_cast<int>(m_wyniki.size());
    }

    int getWynik(int i) const {
        return m_wyniki[i];
    }
};

inline void Wyniki::dodajWynik(int wynik)
{
    m_wyniki.push_back(wynik);

    for (int i = 0; i < m_wyniki.size(); i++) {

        for (int j = i + 1; j < m_wyniki.size(); j++) {

            if (m_wyniki[i] < m_wyniki[j]) {

                int temp = m_wyniki[i];
                m_wyniki[i] = m_wyniki[j];
                m_wyniki[j] = temp;
            }
        }
    }

    if (m_wyniki.size() > MAX_WYNIKOW) {
        m_wyniki.erase(m_wyniki.begin() + MAX_WYNIKOW);
    }
}

inline bool Wyniki::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < m_wyniki.size(); i++) {
        file << m_wyniki[i] << "\n";
    }

    file.close();
    return true;
}

inline bool Wyniki::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    m_wyniki.clear();

    int wynik;

    while (file >> wynik) {
        dodajWynik(wynik);
    }

    file.close();
    return true;
}

inline void Wyniki::draw(sf::RenderTarget& target, const sf::Font& font)
{
    sf::Text tytul(font, "Najlepsze wyniki", 30);
    tytul.setPosition({200.f, 40.f});
    target.draw(tytul);

    if (m_wyniki.empty()) {
        sf::Text brak(font, "Brak wynikow", 24);
        brak.setPosition({230.f, 150.f});
        target.draw(brak);
    }

    int pozycja = 1;

    for (int i = 0; i < m_wyniki.size(); i++) {

        sf::Text tekst(
            font,
            std::to_string(pozycja) + ". " +
            std::to_string(m_wyniki[i]) + " pkt",
            24
        );

        tekst.setPosition({
            250.f,
            100.f + pozycja * 45.f
        });

        target.draw(tekst);

        pozycja++;
    }

    sf::Text powrot(font, "ESC - Powrot do menu", 20);
    powrot.setPosition({210.f, 430.f});
    target.draw(powrot);
}

#endif