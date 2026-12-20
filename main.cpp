#include "game.h"
#include "menu.h"
#include <iostream>

enum class GameMode { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({640u, 480u}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;

    GameMode currentState = GameMode::Menu;

    sf::Clock deltaClock;

    while (window.isOpen()) {

        sf::Time dt = deltaClock.restart();

        while (const auto event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed =
                    event->getIf<sf::Event::KeyPressed>()) {

                if (currentState == GameMode::Menu) {

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter &&
                        menu.getSelectedItem() == 0) {
                        game = Game();
                        currentState = GameMode::Playing;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter &&
                        menu.getSelectedItem() == 1) {

                        if (game.loadGame("zapis.txt")) {
                            currentState = GameMode::Playing;
                        }
                        else {
                            std::cout << "Blad wczytywania gry!" << std::endl;
                        }
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter &&
                        menu.getSelectedItem() == 2) {
                        std::cout << "Wyniki" << std::endl;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter &&
                        menu.getSelectedItem() == 3) {
                        currentState = GameMode::Exiting;
                    }
                }
                else if (currentState == GameMode::Playing) {

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameMode::Menu;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                        game.captureState();

                        std::cout << "Stan gry zapisany w pamieci!" << std::endl;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5) {
                        if (game.saveGame("zapis.txt")) {
                            std::cout << "Gra zapisana!" << std::endl;
                        }
                    }
                }
            }
        }

        if (currentState == GameMode::Exiting) {
            window.close();
        }

        if (!window.isOpen()) {
            break;
        }

        if (currentState == GameMode::Playing) {
            game.update(dt);

            if (game.isGameWon()) {
                std::cout << "WIN! WYGRANA!\n";
                currentState = GameMode::Menu;
            }
        else if (game.isGameOver()) {
            currentState = GameMode::Menu;
        }
}

        window.clear(sf::Color(20, 20, 30));

        if (currentState == GameMode::Menu) {
            menu.draw(window);
        }
        else if (currentState == GameMode::Playing) {
            game.render(window);
        }

        window.display();
    }

    return 0;
}