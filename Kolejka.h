#pragma once
#include "Element.h"
#include <stdexcept>

class Kolejka {
public:
    virtual ~Kolejka() = default;

    virtual void dodaj(int wart, int prio) = 0;
    virtual Element usun() = 0;
    virtual Element peek() const = 0;
    virtual void zmien(int wart, int nowePrio) = 0;

    virtual bool isEmpty() const = 0;
    virtual size_t size() const = 0;
};