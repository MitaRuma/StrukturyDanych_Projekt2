#pragma once
#include "Kolejka.h"
#include <vector>
#include <algorithm>

class Sortowany : public Kolejka {
private:
    std::vector<Element> dane;

public:
    void dodaj(int value, int priority) override {
        Element newElem = { value, priority };
        auto it = std::lower_bound(dane.begin(), dane.end(), newElem);
        dane.insert(it, newElem);
    }

    Element usun() override {
        Element maxElem = dane.back();
        dane.pop_back();
        return maxElem;
    }

    Element peek() const override {
        return dane.back();
    }

    void zmien(int wart, int nowePrio) override {
        for (auto it = dane.begin(); it != dane.end(); ++it) {
            if (it->wart == wart) {
                dane.erase(it);
                break;
            }
        }
        dodaj(wart, nowePrio);
    }

    bool isEmpty() const override { return dane.empty(); }
    size_t size() const override { return dane.size(); }
};