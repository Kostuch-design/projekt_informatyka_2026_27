#include "game.h"
#include "menu.h"
#include "wyniki.h"
#include <iostream>

enum class GameMode { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({640u, 480u}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;

    Wyniki wyniki;
    wyniki.loadFromFile("wyniki.txt");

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
                        currentState = GameMode::Scores;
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
                else if (currentState == GameMode::Scores) {

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameMode::Menu;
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
                std::cout << "Wynik: " << game.getWynik()
                          << " pkt" << std::endl;

                wyniki.dodajWynik(game.getWynik());
                wyniki.saveToFile("wyniki.txt");

                currentState = GameMode::Menu;
            }
            else if (game.isGameOver()) {

                std::cout << "MISS! KONIEC GRY\n";
                std::cout << "Wynik: " << game.getWynik()
                          << " pkt" << std::endl;

                wyniki.dodajWynik(game.getWynik());
                wyniki.saveToFile("wyniki.txt");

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
        else if (currentState == GameMode::Scores) {
            wyniki.draw(window, menu.getFont());
        }

        window.display();
    }

    return 0;
}