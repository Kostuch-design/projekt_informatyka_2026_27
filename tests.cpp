#include "tests.h"

int main()
{
    Tests tests;

    int tryb;
    int wybor = 0;
    bool wynik;

    std::cout << "===== WYBIERZ TRYB TESTOWANIA =====" << std::endl;
    std::cout << "0. Test automatyczny" << std::endl;
    std::cout << "1. Menu testow" << std::endl;
    std::cout << "Wybierz tryb: ";
    std::cin >> tryb;

    if (tryb == 1) {

        std::cout << "===== MENU TESTOW =====" << std::endl;
        std::cout << "0. Wszystkie testy" << std::endl;
        std::cout << "1. Test punktow zycia bloku" << std::endl;
        std::cout << "2. Test zniszczenia bloku" << std::endl;
        std::cout << "3. Test ruchu paletki" << std::endl;
        std::cout << "4. Test granic paletki" << std::endl;
        std::cout << "5. Test ruchu pilki" << std::endl;
        std::cout << "6. Test odbicia pilki" << std::endl;
        std::cout << "7. Test zapisu i odczytu gry" << std::endl;
        std::cout << "8. Test rankingu wynikow" << std::endl;
        std::cout << "9. Test zapisu i odczytu wynikow" << std::endl;

        std::cout << "Wybierz test: ";
        std::cin >> wybor;
    }
    else if (tryb != 0) {
        std::cout << "Nieprawidlowy tryb" << std::endl;
        return 1;
    }

    if (wybor == 0) {

        bool wynik1 = tests.testStone();
        bool wynik2 = tests.testStoneDestroyed();
        bool wynik3 = tests.testPaletka();
        bool wynik4 = tests.testPaletkaBounds();
        bool wynik5 = tests.testPilka();
        bool wynik6 = tests.testBounce();
        bool wynik7 = tests.testGameState();
        bool wynik8 = tests.testWyniki();
        bool wynik9 = tests.testWynikiFile();

        wynik = wynik1 && wynik2 && wynik3 && wynik4 &&
                wynik5 && wynik6 && wynik7 && wynik8 && wynik9;
    }
    else if (wybor == 1) {
        wynik = tests.testStone();
    }
    else if (wybor == 2) {
        wynik = tests.testStoneDestroyed();
    }
    else if (wybor == 3) {
        wynik = tests.testPaletka();
    }
    else if (wybor == 4) {
        wynik = tests.testPaletkaBounds();
    }
    else if (wybor == 5) {
        wynik = tests.testPilka();
    }
    else if (wybor == 6) {
        wynik = tests.testBounce();
    }
    else if (wybor == 7) {
        wynik = tests.testGameState();
    }
    else if (wybor == 8) {
        wynik = tests.testWyniki();
    }
    else if (wybor == 9) {
    wynik = tests.testWynikiFile();
    }
    else {
        std::cout << "Nieprawidlowy wybor" << std::endl;
        return 1;
    }

    if (wynik) {
        return 0;
    }
    else {
        return 1;
    }
}