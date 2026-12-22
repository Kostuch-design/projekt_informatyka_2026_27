
# Arkanoid – projekt Informatyka II

## Opis projektu

Projekt gry Arkanoid realizowany w języku C++ z wykorzystaniem
biblioteki SFML 3.1.0.

Celem projektu jest praktyczne wykorzystanie programowania
obiektowego, hermetyzacji, kontenerów STL, obsługi zdarzeń,
maszyny stanów, strumieni plikowych oraz testowania automatycznego.

## Funkcjonalności

- Sterowanie paletką i poruszanie się piłki.
- Obsługa kolizji ze ścianami, paletką i blokami.
- Generowanie bloków o różnej liczbie punktów życia.
- Zmiana koloru bloków za pomocą tablicy LUT.
- Dynamiczne usuwanie zniszczonych bloków z wektora.
- Menu główne i maszyna stanów.
- Obsługa wygranej i przegranej.
- Zapisywanie i wczytywanie stanu rozgrywki.
- Naliczanie punktów za zniszczone bloki.
- Ranking pięciu najlepszych wyników.
- Automatyczne i selektywne testowanie metod i klas.

## Struktura projektu

| Plik | Przeznaczenie |
|------|---------------|
| `main.cpp` | Główna pętla programu, obsługa zdarzeń i maszyna stanów |
| `game.h` | Deklaracja klasy Game |
| `game.cpp` | Implementacja mechaniki rozgrywki |
| `paletka.h` | Klasa Paletka – ruch i granice planszy |
| `pilka.h` | Klasa Pilka – ruch, odbicia i kolizje |
| `stone.h` | Klasa stone – punkty życia i niszczenie bloków |
| `menu.h` | Klasa Menu – obsługa menu głównego |
| `gamestate.h` | Klasa GameState – zapis i odczyt stanu gry |
| `wyniki.h` | Klasa Wyniki – zarządzanie rankingiem |
| `tests.h` | Klasa Tests – implementacja metod testowych |
| `tests.cpp` | Niezależny program testowy |
| `zajecia4.cpp`, `zajecia5.cpp` | Wcześniejsze wersje projektu |

Logika programu została rozdzielona pomiędzy klasy
o jasno określonej odpowiedzialności.

Dane wewnętrzne klas są przechowywane w sekcjach `private`,
natomiast dostęp do nich odbywa się za pomocą metod publicznych.

## Maszyna stanów

Do zarządzania stanem programu wykorzystano `enum class GameMode`.

| Stan | Przeznaczenie |
|------|---------------|
| Menu | Menu główne |
| Playing | Właściwa rozgrywka |
| Scores | Wyświetlanie rankingu |
| Exiting | Zakończenie programu |

Po wygranej, przegranej lub naciśnięciu ESC podczas rozgrywki
program powraca do menu głównego.

## Mechanika gry

Plansza składa się z 42 bloków rozmieszczonych
w 6 kolumnach i 7 wierszach.

| Punkty życia bloku | Kolor |
|--------------------|-------|
| 3 | Niebieski |
| 2 | Żółty |
| 1 | Czerwony |
| 0 | Blok zostaje usunięty |

Każde trafienie zmniejsza liczbę punktów życia bloku.
Po osiągnięciu zera blok zostaje usunięty z wektora.

Za każdy zniszczony blok gracz otrzymuje 10 punktów.
Maksymalny wynik wynosi 420 punktów.

Po zakończeniu rozgrywki w konsoli wyświetlany jest
komunikat o wygranej lub przegranej oraz uzyskany wynik.

## Zapisywanie i wczytywanie gry

Za przechowywanie stanu rozgrywki odpowiada klasa `GameState`.

Zapis obejmuje:

- Pozycję paletki.
- Pozycję i prędkość piłki.
- Pozycje i punkty życia pozostałych bloków.

Klasa wykorzystuje metody `capture()`, `saveToFile()`,
`loadFromFile()` oraz `apply()`.

Dane zapisywane są w pliku `zapis.txt` za pomocą strumieni
`std::ofstream` i `std::ifstream`.

Wynik gry jest obliczany na podstawie liczby zniszczonych
bloków, dlatego zostaje odtworzony po wczytaniu rozgrywki.

## Ranking najlepszych wyników

Za obsługę rankingu odpowiada osobna klasa `Wyniki`.

Wyniki przechowywane są w kontenerze `std::vector<int>`.

Klasa umożliwia:

- Dodawanie i sortowanie wyników w kolejności malejącej.
- Przechowywanie maksymalnie pięciu najlepszych wyników.
- Usuwanie najsłabszego wyniku po przekroczeniu limitu.
- Zapisywanie i odczytywanie rankingu z pliku `wyniki.txt`.
- Graficzne wyświetlanie rankingu w menu.

Sortowanie odbywa się podczas dodawania wyniku,
a nie podczas każdej klatki renderowania.

## Automatyczne i selektywne testowanie

Moduł testowania został wydzielony do klasy `Tests`
i jest uruchamiany niezależnie od głównego programu gry.

### Dostępne testy

| Metoda | Przeznaczenie |
|--------|---------------|
| `testStone()` | Zmniejszanie punktów życia bloku |
| `testStoneDestroyed()` | Zniszczenie bloku |
| `testPaletka()` | Ruch paletki |
| `testPaletkaBounds()` | Granice poruszania się paletki |
| `testPilka()` | Ruch piłki |
| `testBounce()` | Zmiana kierunku ruchu piłki |
| `testGameState()` | Zapis, odczyt i odtworzenie stanu gry |
| `testWyniki()` | Sortowanie i ograniczanie rankingu |
| `testWynikiFile()` | Zapis i odczyt rankingu |

Program umożliwia wybór jednego z dwóch trybów:

- Test automatyczny – wykonanie wszystkich dziewięciu testów.
- Menu testów – selektywne uruchomienie wybranego testu.

Testy wykorzystują instrukcje warunkowe oraz typ `bool`
do automatycznego porównywania wyników rzeczywistych
z oczekiwanymi.

Program wyświetla komunikaty `TEST OK` lub `TEST FAILED`
i zwraca kod zakończenia 0 w przypadku powodzenia
lub 1 w przypadku niepowodzenia.

Testowanie odbywa się bez uruchamiania głównej aplikacji.
Do testów operacji plikowych wykorzystywane są osobne
pliki `test_zapis.txt` i `test_wyniki.txt`.


## Sterowanie

| Klawisz | Działanie |
|---------|-----------|
| A / strzałka w lewo | Ruch paletki w lewo |
| D / strzałka w prawo | Ruch paletki w prawo |
| Strzałka w górę / dół | Nawigacja w menu |
| Enter | Zatwierdzenie wyboru |
| P | Zapis stanu gry w pamięci RAM |
| F5 | Zapis stanu gry do pliku |
| ESC | Powrót do menu głównego |

## Kompilacja i uruchamianie

Projekt wymaga biblioteki SFML 3.1.0 oraz pliku
czcionki `arial.ttf` w katalogu roboczym programu.


## Wykorzystane technologie

- C++17
- SFML 3.1.0
- Programowanie obiektowe (OOP)
- STL
- Strumienie plikowe fstream
- Maszyna stanów
- Testy jednostkowe i integracyjne
- Visual Studio Code
- GCC / MinGW

