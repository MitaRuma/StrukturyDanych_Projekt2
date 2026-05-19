#pragma once
#include "Kolejka.h"
#include <vector>
#include <algorithm>

class Niesortowany : public Kolejka {
private:
    std::vector<Element> dane;

    int znajdzMax() const {
        int maxIdx = 0;
        for (size_t i = 1; i < dane.size(); ++i) {
            if (dane[i].prio > dane[maxIdx].prio) {
                maxIdx = i;
            }
        }
        return maxIdx;
    }

public:
    void dodaj(int wart, int prio) override {
        dane.push_back({ wart, prio });
    }

    Element usun() override {
        int maxIdx = znajdzMax();
        Element maxElem = dane[maxIdx];
        std::swap(dane[maxIdx], dane.back());
        dane.pop_back();
        return maxElem;
    }

    Element peek() const override {
        int maxIdx = znajdzMax();
        return dane[maxIdx];
    }

    void zmien(int wart, int nowePrio) override {
        for (auto& elem : dane) {
            if (elem.wart == wart) {
                elem.prio = nowePrio;
                return;
            }
        }
    }

    bool isEmpty() const override { return dane.empty(); }
    size_t size() const override { return dane.size(); }
};