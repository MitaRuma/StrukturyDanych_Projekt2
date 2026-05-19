#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <vector>
#include <string>
#include "Niesortowany.h"
#include "Sortowany.h"
#include "Kopiec.h"


int generujPriorytet(const std::string& struktura, const std::string& przypadek, int i, int n) {
    if (przypadek == "Srednio") {
        return rand() % 100000;
    }

    if (struktura == "W. Posortowany") {
        if (przypadek == "Optymistycznie") return i;
        if (przypadek == "Pesymistycznie") return n - i;
    }

    if (struktura == "Kopiec") {
        if (przypadek == "Optymistycznie") return n - i;
        if (przypadek == "Pesymistycznie") return i;
    }

    return rand() % 100000;
}

int main() {
    std::vector<int> rozmiaryN = { 1000, 5000, 10000, 20000 };
    std::vector<std::string> przypadki = { "Optymistycznie", "Srednio", "Pesymistycznie" };
    std::vector<std::string> nazwyStruktur = { "W. Nieposortowany", "W. Posortowany", "Kopiec" };

    const int REPETITIONS = 10; // ile powtorzen testu

    //zapis do .csv
    std::ofstream csvFile("wyniki_kolejka.csv");
    if (!csvFile.is_open()) {
        std::cerr << "Nie utworzono plik CSV!!!!!!!!!!!!!!!!\n";
        return 1;
    }

    csvFile << "Struktura;Rozmiar_N;Przypadek;Insert_ms;Peek_us;ZmienPrio_ms;Usun_ms\n";

    std::cout << "=== START ===\n\n";

    for (const auto& nazwaStruktury : nazwyStruktur) {
        for (int n : rozmiaryN) {
            for (const auto& przypadek : przypadki) {

                double avgInsertTime = 0;
                double avgPeekTime = 0;
                double avgChangeTime = 0;
                double avgExtractTime = 0;

                std::cout << "Test: " << nazwaStruktury << " | N = " << n << " | Przypadek: " << przypadek << "...\n";

                for (int r = 0; r < REPETITIONS; ++r) {
                    srand(42 + r); //inny seed dla kazdego powtorzenia

                    Kolejka* q = nullptr;
                    if (nazwaStruktury == "W. Nieposortowany") q = new Niesortowany();
                    else if (nazwaStruktury == "W. Posortowany") q = new Sortowany();
                    else if (nazwaStruktury == "Kopiec") q = new Kopiec();

                    //dodawanie
                    auto start = std::chrono::high_resolution_clock::now();
                    for (int i = 0; i < n; ++i) {
                        int prio = generujPriorytet(nazwaStruktury, przypadek, i, n);
                        q->dodaj(i, prio);
                    }
                    auto end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double, std::milli> insertDur = end - start;
                    avgInsertTime += insertDur.count();

                    //peek
                    start = std::chrono::high_resolution_clock::now();
                    volatile Element el = q->peek();
                    end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double, std::micro> peekDur = end - start;
                    avgPeekTime += peekDur.count();

                    //zmiana prio
                    start = std::chrono::high_resolution_clock::now();
                    q->zmien(n / 2, 999999);
                    end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double, std::milli> changeDur = end - start;
                    avgChangeTime += changeDur.count();

                    //usuwanie
                    start = std::chrono::high_resolution_clock::now();
                    for (int i = 0; i < n; ++i) {
                        q->usun();
                    }
                    end = std::chrono::high_resolution_clock::now();
                    std::chrono::duration<double, std::milli> extractDur = end - start;
                    avgExtractTime += extractDur.count();

                    delete q;
                }

                //srednie arytm.
                avgInsertTime /= REPETITIONS;
                avgPeekTime /= REPETITIONS;
                avgChangeTime /= REPETITIONS;
                avgExtractTime /= REPETITIONS;

                //zapis
                csvFile << nazwaStruktury << ";"
                    << n << ";"
                    << przypadek << ";"
                    << avgInsertTime << ";"
                    << avgPeekTime << ";"
                    << avgChangeTime << ";"
                    << avgExtractTime << "\n";
            }
        }
        std::cout << "-> Koniec dla: " << nazwaStruktury << "\n\n";
    }

    csvFile.close();
    std::cout << "=== Wyniki zapisano do pliku ===\n";

    return 0;
}