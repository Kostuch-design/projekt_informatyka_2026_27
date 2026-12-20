# Arkanoid – projekt Informatyka II

## Opis programu

Projekt gry Arkanoid realizowany w języku C++ z wykorzystaniem
biblioteki SFML 3.1.0.

Program wykorzystuje podstawy programowania obiektowego,
kontenery biblioteki STL, obsługę zdarzeń, maszynę stanów
oraz strumienie plikowe.

## Aktualne funkcjonalności

- Sterowanie paletką za pomocą klawiatury.
- Poruszanie się piłki.
- Kolizje piłki ze ścianami, paletką i blokami.
- Odbijanie piłki od bloków w osiach X i Y.
- Dynamiczne generowanie kolorowych bloków o różnej liczbie punktów życia.
- Zmniejszanie punktów życia bloków po trafieniu piłką.
- Zmiana koloru bloków w zależności od liczby punktów życia
  z wykorzystaniem tablicy LUT.
- Usuwanie zniszczonych bloków za pomocą metody `erase()`.
- Zarządzanie blokami za pomocą kontenera `std::vector`.
- Pomiar czasu pomiędzy kolejnymi klatkami gry.
- Podział programu na osobne klasy.
- Menu główne z możliwością wyboru opcji.
- Zarządzanie stanami programu za pomocą maszyny stanów.
- Rozpoczynanie nowej rozgrywki.
- Automatyczny powrót do menu po przegranej.
- Powrót do menu za pomocą klawisza ESC.
- Przechowywanie aktualnego stanu gry w pamięci RAM.
- Zapisywanie stanu gry do pliku tekstowego.
- Wczytywanie zapisanej rozgrywki z pliku.
- Odtwarzanie pozycji paletki, pozycji i prędkości piłki
  oraz rozmieszczenia i punktów życia bloków.

## Refaktoryzacja kodu

Logika rozgrywki została wydzielona do klasy `Game`,
natomiast zarządzanie oknem, główną pętlą programu i obsługą
zdarzeń odbywa się w pliku `main.cpp`.

Klasa `Game` nie posiada własnego obiektu `sf::RenderWindow`.
Rysowanie obiektów odbywa się na celu przekazanym przez
referencję typu `sf::RenderTarget&`.

Zastosowany podział metod klasy Game:

- `Game()` – inicjalizacja gry i generowanie bloków.
- `update(sf::Time dt)` – aktualizacja stanu gry, obsługa
  kolizji i usuwanie zniszczonych bloków.
- `render(sf::RenderTarget& target)` – rysowanie obiektów gry.
- `isGameOver()` – sprawdzanie warunku zakończenia rozgrywki.
- `captureState()` – zapis aktualnego stanu gry w pamięci.
- `saveGame()` – zapis stanu gry do pliku.
- `loadGame()` – odczyt i odtworzenie zapisanego stanu gry.

Refaktoryzacja zwiększa czytelność kodu, rozdziela
odpowiedzialność poszczególnych klas i ułatwia dalszy
rozwój projektu.

## Menu główne

Menu zostało zaimplementowane w klasie `Menu` z wykorzystaniem
kontenera `std::vector<sf::Text>`.

Dostępne opcje:

- Nowa gra – rozpoczęcie nowej rozgrywki.
- Wczytaj grę – odtworzenie rozgrywki zapisanej w pliku.
- Wyniki – opcja przygotowana do dalszego rozwoju.
- Wyjście – zakończenie działania programu.

Zastosowanie kontenera `std::vector` pozwala na dodawanie
kolejnych elementów menu bez konieczności modyfikowania
metod odpowiedzialnych za nawigację i rysowanie.

## Maszyna stanów

Do zarządzania aktualnym stanem programu wykorzystano
typ wyliczeniowy `enum class GameMode`.

Dostępne stany:

| Stan | Przeznaczenie |
|------|---------------|
| Menu | Wyświetlanie menu głównego |
| Playing | Właściwa rozgrywka |
| Scores | Stan przygotowany do wyświetlania wyników |
| Exiting | Zakończenie programu |

Logika rozgrywki jest aktualizowana wyłącznie w stanie
`Playing`. Po przegranej lub naciśnięciu klawisza ESC
program powraca do stanu `Menu`.

## Zapisywanie i wczytywanie stanu gry

Do przechowywania aktualnego stanu rozgrywki została
utworzona klasa `GameState` oraz struktura `BlockData`.

Klasa GameState przechowuje:

- Pozycję paletki.
- Pozycję piłki.
- Wektor prędkości piłki.
- Wektor danych bloków zawierający ich współrzędne
  oraz punkty życia.

Zastosowane metody klasy GameState:

- `capture()` – pobieranie aktualnego stanu obiektów gry.
- `saveToFile()` – zapis danych do pliku tekstowego.
- `loadFromFile()` – odczyt danych z pliku tekstowego.
- `apply()` – odtworzenie stanu rzeczywistych obiektów gry.

Do zapisu wykorzystano strumień `std::ofstream`,
natomiast do odczytu strumień `std::ifstream`.

Dane zapisywane są w pliku `zapis.txt` w następującym formacie:

    PADDLE 50 440
    BALL 20 368 4 -3
    BLOCKS_COUNT 3
    0 50 3
    107 50 2
    214 50 1

Poszczególne linie zawierają pozycję paletki,
pozycję i prędkość piłki, liczbę pozostałych bloków
oraz współrzędne i punkty życia każdego bloku.

Podczas odtwarzania rozgrywki wykorzystywane są również:

- `Paletka::setPosition()` – ustawienie pozycji paletki.
- `Pilka::reset()` – ustawienie pozycji i prędkości piłki.
- `stone::getHP()` – pobieranie punktów życia bloku
  podczas zapisywania rozgrywki.

## Mechanika rozbijania bloków

Bloki posiadają różną liczbę punktów życia, której
odpowiadają określone kolory:

| Punkty życia | Kolor |
|--------------|-------|
| 3 | Niebieski |
| 2 | Żółty |
| 1 | Czerwony |
| 0 | Blok zostaje usunięty |

Każde trafienie piłką zmniejsza liczbę punktów życia
bloku o jeden. Po osiągnięciu zera blok zostaje oznaczony
jako zniszczony i usunięty z wektora.

## Struktura projektu

- `main.cpp` – główna pętla programu, zarządzanie oknem,
  obsługa zdarzeń i maszyna stanów.
- `game.h` – deklaracja klasy Game.
- `game.cpp` – implementacja metod klasy Game.
- `gamestate.h` – klasa odpowiedzialna za przechowywanie,
  zapisywanie i odtwarzanie stanu gry.
- `menu.h` – klasa odpowiedzialna za menu główne.
- `paletka.h` – klasa odpowiedzialna za paletkę.
- `pilka.h` – klasa odpowiedzialna za piłkę, jej ruch i kolizje.
- `stone.h` – klasa odpowiedzialna za bloki, ich wytrzymałość,
  zmianę koloru i niszczenie.
- `zajecia4.cpp` – wcześniejsza wersja gry.
- `zajecia5.cpp` – wcześniejsza wersja z dodanymi blokami.

## Sterowanie

| Klawisz | Działanie |
|---------|-----------|
| A lub strzałka w lewo | Ruch paletki w lewo |
| D lub strzałka w prawo | Ruch paletki w prawo |
| Strzałka w górę | Wybór poprzedniej opcji menu |
| Strzałka w dół | Wybór następnej opcji menu |
| Enter | Zatwierdzenie wyboru w menu |
| P | Zapis stanu gry w pamięci RAM |
| F5 | Zapis stanu gry do pliku |
| ESC | Powrót do menu głównego |

## Wymagania uruchomieniowe

Do prawidłowego wyświetlania menu wymagany jest plik
czcionki `arial.ttf` znajdujący się w katalogu roboczym
programu.

Plik zapisu `zapis.txt` jest tworzony automatycznie
po naciśnięciu klawisza F5.

## Wykorzystane technologie

- C++17
- SFML 3.1.0
- STL
- Strumienie plikowe fstream
- Visual Studio Code
- GCC / MinGW
- Git i GitHub
