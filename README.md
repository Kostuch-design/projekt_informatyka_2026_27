# Arkanoid – projekt Informatyka II

## Opis programu

Projekt gry Arkanoid realizowany w języku C++ z wykorzystaniem biblioteki SFML 3.1.0.

Program wykorzystuje podstawy programowania obiektowego oraz kontenery biblioteki STL.

## Aktualne funkcjonalności

- Sterowanie paletką za pomocą klawiatury.
- Poruszanie się piłki.
- Kolizje piłki ze ścianami i paletką.
- Dynamiczne generowanie kolorowych bloków o różnej liczbie punktów życia.
- Zakończenie gry po utracie piłki.
- Zarządzanie blokami za pomocą kontenera `std::vector`.
- Pomiar czasu pomiędzy kolejnymi klatkami gry.
- Podział programu na osobne klasy.

## Refaktoryzacja kodu

Logika gry została przeniesiona z pliku `main.cpp` do klasy `Game`.

Klasa `Game` odpowiada za inicjalizację obiektów, zarządzanie główną pętlą gry, obsługę zdarzeń, aktualizację stanu gry oraz rysowanie obiektów.

Zastosowany podział metod:

- `Game()` – inicjalizacja gry i generowanie bloków.
- `run()` – główna pętla gry.
- `processEvents()` – obsługa zdarzeń.
- `update(sf::Time dt)` – aktualizacja stanu gry.
- `render()` – rysowanie obiektów.

Refaktoryzacja zwiększa czytelność kodu i ułatwia dalszy rozwój projektu bez konieczności przebudowywania głównej pętli gry.

## Struktura projektu

- `main.cpp` – tworzenie i uruchamianie obiektu klasy Game.
- `game.h` – deklaracja klasy Game.
- `game.cpp` – implementacja metod klasy Game.
- `paletka.h` – klasa odpowiedzialna za paletkę.
- `pilka.h` – klasa odpowiedzialna za piłkę.
- `stone.h` – klasa odpowiedzialna za bloki.
- `zajecia4.cpp` – wcześniejsza wersja gry.
- `zajecia5.cpp` – wersja z dodanymi blokami.

## Sterowanie

- A lub strzałka w lewo – ruch paletki w lewo.
- D lub strzałka w prawo – ruch paletki w prawo.

## Wykorzystane technologie

- C++
- SFML 3.1.0
- STL
- Visual Studio Code
- GCC / MinGW
- Git i GitHub
