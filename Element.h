#pragma once

struct Element {
    int wart;
    int prio;

    bool operator<(const Element& other) const {
        return prio < other.prio;
    }
    bool operator>(const Element& other) const {
        return prio > other.prio;
    }
};