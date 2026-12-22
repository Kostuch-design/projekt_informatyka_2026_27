
# Arkanoid – projekt Informatyka II

## Opis programu

Projekt gry Arkanoid realizowany w języku C++ z wykorzystaniem
biblioteki SFML 3.1.0.

Program wykorzystuje podstawy programowania obiektowego,
kontenery biblioteki STL, obsługę zdarzeń, maszynę stanów,
strumienie plikowe oraz automatyczne testowanie metod i klas.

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
- Sprawdzanie warunku wygranej po zniszczeniu wszystkich bloków.
- Automatyczny powrót do menu po wygranej.
- Automatyczne testowanie poprawności działania poszczególnych klas i metod.
- Selektywne uruchamianie wybranych testów.
- Wydzielenie logiki testowania do osobnej klasy `Tests`.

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
- `isGameOver()` – sprawdzanie warunku przegranej.
- `isGameWon()` – sprawdzanie warunku wygranej.
- `captureState()` – zapis aktualnego stanu gry w pamięci.
- `saveGame()` – zapis stanu gry do pliku.
- `loadGame()` – odczyt i odtworzenie zapisanego stanu gry.

Logika testowania została wydzielona do osobnej klasy `Tests`,
natomiast wybór trybu testowania oraz uruchamianie testów
odbywa się w pliku `tests.cpp`.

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
`Playing`. Po wygranej, przegranej lub naciśnięciu klawisza ESC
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

## Obsługa wygranej i przegranej

Do sprawdzania warunków zakończenia rozgrywki
wykorzystano dwie metody klasy `Game`:

- `isGameOver()` – sprawdza, czy piłka opuściła planszę
  przez dolną krawędź.
- `isGameWon()` – sprawdza, czy wszystkie bloki zostały
  zniszczone.

Warunek wygranej jest sprawdzany za pomocą metody
`empty()` kontenera `std::vector`.

Po zniszczeniu wszystkich bloków program wyświetla
w konsoli komunikat o wygranej i powraca do menu głównego.

W przypadku przegranej program również powraca
do menu głównego.

## Moduł automatycznego i selektywnego testowania

W celu zapewnienia niezależności klas oraz możliwości
automatycznego sprawdzania poprawności działania programu
utworzono osobny moduł testowania.

Logika testowania została wydzielona do klasy `Tests`
w pliku `tests.h`, natomiast plik `tests.cpp` odpowiada
za wybór trybu testowania, obsługę menu testowego
oraz uruchamianie poszczególnych testów.

Program testowy działa niezależnie od głównej aplikacji,
bez konieczności uruchamiania okna graficznego i rozgrywki.

### Dostępne metody klasy Tests

| Metoda | Przeznaczenie |
|--------|---------------|
| `testStone()` | Sprawdzenie zmniejszania punktów życia bloku |
| `testStoneDestroyed()` | Sprawdzenie zniszczenia bloku |
| `testPaletka()` | Sprawdzenie ruchu paletki w lewo i prawo |
| `testPaletkaBounds()` | Sprawdzenie granic poruszania się paletki |
| `testPilka()` | Sprawdzenie ruchu piłki |
| `testBounce()` | Sprawdzenie zmiany kierunku ruchu piłki |
| `testGameState()` | Sprawdzenie zapisu, odczytu i odtworzenia stanu gry |

Każda metoda testowa tworzy obiekty potrzebne do wykonania
danego testu, wywołuje odpowiednią metodę i porównuje
uzyskany rezultat z oczekiwaną wartością.

Test `testGameState()` sprawdza również współpracę klas
`GameState`, `Paletka`, `Pilka` oraz `stone` bez uruchamiania
całej aplikacji.

### Tryby testowania

Po uruchomieniu programu użytkownik może wybrać
jeden z dwóch trybów:

    ===== WYBIERZ TRYB TESTOWANIA =====
    0. Test automatyczny
    1. Menu testow

Tryb automatyczny umożliwia wykonanie wszystkich siedmiu
testów bez konieczności wybierania każdego z nich osobno.

Tryb selektywny umożliwia uruchomienie konkretnego testu
lub wszystkich testów za pomocą menu.

    ===== MENU TESTOW =====
    0. Wszystkie testy
    1. Test punktow zycia bloku
    2. Test zniszczenia bloku
    3. Test ruchu paletki
    4. Test granic paletki
    5. Test ruchu pilki
    6. Test odbicia pilki
    7. Test zapisu i odczytu gry

### Weryfikacja wyników testowania

Do sprawdzania poprawności działania metod wykorzystano
instrukcje warunkowe oraz typ logiczny `bool`.

Każda metoda testowa zwraca:

- `true` – test zakończony powodzeniem.
- `false` – test zakończony niepowodzeniem.

W zależności od uzyskanego rezultatu program wyświetla
odpowiedni komunikat:

- TEST OK – uzyskana wartość jest zgodna z oczekiwaną.
- TEST FAILED – uzyskana wartość jest niezgodna z oczekiwaną.

Program zwraca kod zakończenia 0 w przypadku powodzenia
oraz 1 w przypadku niepowodzenia testowania.

### Przykładowy wynik automatycznego testowania

    TEST OK - trafienie bloku
    TEST OK - zniszczenie bloku
    TEST OK - ruch paletki
    TEST OK - granice paletki
    TEST OK - ruch pilki
    TEST OK - odbicie pilki
    TEST OK - zapis i odczyt stanu gry

Poprawność działania mechanizmu testowania została
zweryfikowana również poprzez tymczasową zmianę
oczekiwanej wartości w jednym z testów.

Program prawidłowo wykrył niezgodność i wyświetlił
komunikat TEST FAILED. Po zakończeniu weryfikacji
przywrócono poprawną wartość.

Test zapisu i odczytu stanu gry wykorzystuje osobny
plik `test_zapis.txt`, dzięki czemu nie nadpisuje
właściwego pliku zapisu rozgrywki `zapis.txt`.

Zastosowane rozwiązanie umożliwia:

- Selektywne uruchamianie testów.
- Sprawdzanie jednostkowe poszczególnych metod.
- Testowanie klas niezależnie od głównej aplikacji.
- Automatyczne sprawdzanie uzyskanych rezultatów.
- Wykrywanie błędów podczas dalszego rozwoju projektu.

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
- `tests.h` – deklaracja i implementacja klasy Tests,
  odpowiedzialnej za testowanie metod i klas projektu.
- `tests.cpp` – niezależny program testowy, odpowiedzialny
  za wybór trybu testowania oraz uruchamianie testów.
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

Do kompilacji i uruchomienia projektu wymagana jest
odpowiednio skonfigurowana biblioteka SFML 3.1.0.

Plik zapisu `zapis.txt` jest tworzony automatycznie
po naciśnięciu klawisza F5.

Plik `test_zapis.txt` jest tworzony automatycznie
podczas wykonywania testu `testGameState()`.

## Kompilacja i uruchamianie

### Kompilacja głównego programu

```powershell
g++ -std=c++17 main.cpp game.cpp -o main.exe -lsfml-graphics -lsfml-window -lsfml-system
```

Uruchomienie gry:

```powershell
.\main.exe
```

### Kompilacja programu testowego

```powershell
g++ -std=c++17 tests.cpp -o tests.exe -lsfml-graphics -lsfml-window -lsfml-system
```

Uruchomienie testów:

```powershell
.\tests.exe
```

W zależności od konfiguracji środowiska może być konieczne
podanie dodatkowych ścieżek do nagłówków i bibliotek SFML
za pomocą parametrów `-I` oraz `-L`.

Główny program gry oraz program testowy są kompilowane
osobno, ponieważ pliki `main.cpp` i `tests.cpp` posiadają
niezależne funkcje `main()`.

## Wykorzystane technologie

- C++17
- SFML 3.1.0
- STL
- Strumienie plikowe fstream
- Maszyna stanów
- Testy jednostkowe
- Testy integracyjne
- Automatyczne i selektywne testowanie
- Visual Studio Code
- GCC / MinGW
- Git i GitHub
