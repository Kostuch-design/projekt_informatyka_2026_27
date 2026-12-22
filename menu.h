#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <stdexcept>

class Menu {
private:
    sf::Font font;
    std::vector<sf::Text> menu;
    int selectedItem = 0;

public:
    Menu(float width, float height)
    {
        if (!font.openFromFile("arial.ttf")) {
            throw std::runtime_error("Blad wczytania czcionki");
        }

        std::vector<sf::String> napisy = {
            "Nowa gra",
            "Wczytaj gre",
            "Wyniki",
            L"Wyjscie"
        };

        for (int i = 0; i < napisy.size(); i++) {

            sf::Text text(font, napisy[i], 30);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin({
                bounds.position.x + bounds.size.x / 2,
                bounds.position.y + bounds.size.y / 2
            });

            text.setPosition({
                width / 2,
                height / (napisy.size() + 1) * (i + 1)
            });

            text.setFillColor(sf::Color::White);

            menu.push_back(text);
        }

        menu[selectedItem].setFillColor(sf::Color::Red);
    }

    void draw(sf::RenderTarget& target)
    {
        for (int i = 0; i < menu.size(); i++) {
            target.draw(menu[i]);
        }
    }

    void moveUp()
    {
        if (selectedItem > 0) {
            menu[selectedItem].setFillColor(sf::Color::White);

            selectedItem--;

            menu[selectedItem].setFillColor(sf::Color::Red);
        }
    }

    void moveDown()
    {
        if (selectedItem < static_cast<int>(menu.size()) - 1) {
            menu[selectedItem].setFillColor(sf::Color::White);

            selectedItem++;

            menu[selectedItem].setFillColor(sf::Color::Red);
        }
    }

    int getSelectedItem() const
    {
        return selectedItem;
    }

    const sf::Font& getFont() const {
        return font;
    }
};

#endif