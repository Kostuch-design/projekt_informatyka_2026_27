# Arkanoid – projekt Informatyka II

## Opis programu

Projekt gry Arkanoid realizowany w języku C++ z wykorzystaniem biblioteki SFML 3.1.0.

Program wykorzystuje podstawy programowania obiektowego oraz kontenery biblioteki STL.

## Aktualne funkcjonalności

- Sterowanie paletką za pomocą klawiatury.
- Poruszanie się piłki.
- Kolizje piłki ze ścianami, paletką i blokami.
- Odbijanie piłki od bloków w osiach X i Y.
- Dynamiczne generowanie kolorowych bloków o różnej liczbie punktów życia.
- Zmniejszanie punktów życia bloków po trafieniu piłką.
- Zmiana koloru bloków w zależności od liczby punktów życia z wykorzystaniem tablicy LUT.
- Usuwanie zniszczonych bloków za pomocą metody `erase()`.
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
- `update(sf::Time dt)` – aktualizacja stanu gry, obsługa kolizji i usuwanie zniszczonych bloków.
- `render()` – rysowanie obiektów.

Refaktoryzacja zwiększa czytelność kodu i ułatwia dalszy rozwój projektu bez konieczności przebudowywania głównej pętli gry.

## Mechanika rozbijania bloków

Bloki posiadają różną liczbę punktów życia, której odpowiadają określone kolory:

| Punkty życia | Kolor |
|---|---|
| 3 | Niebieski |
| 2 | Żółty |
| 1 | Czerwony |
| 0 | Blok zostaje usunięty |

Każde trafienie piłką zmniejsza liczbę punktów życia bloku o jeden. Po osiągnięciu zera blok zostaje oznaczony jako zniszczony i usunięty z wektora.

## Struktura projektu

- `main.cpp` – tworzenie i uruchamianie obiektu klasy Game.
- `game.h` – deklaracja klasy Game.
- `game.cpp` – implementacja metod klasy Game.
- `paletka.h` – klasa odpowiedzialna za paletkę.
- `pilka.h` – klasa odpowiedzialna za piłkę, jej ruch i kolizje.
- `stone.h` – klasa odpowiedzialna za bloki, ich wytrzymałość, zmianę koloru i niszczenie.
- `zajecia4.cpp` – wcześniejsza wersja gry.
- `zajecia5.cpp` – wcześniejsza wersja z dodanymi blokami.

## Sterowanie

- A lub strzałka w lewo – ruch paletki w lewo.
- D lub strzałka w prawo – ruch paletki w prawo.

## Wykorzystane technologie

- C++
- SFML 3.1.0
- STL
- Visual Studio Code
- GCC / MinGW
