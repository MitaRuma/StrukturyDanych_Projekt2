#pragma once
#include "Kolejka.h"
#include <vector>
#include <algorithm>

class Kopiec : public Kolejka {
private:
    std::vector<Element> heap;

    void heapifyUp(int id) {
        while (id > 0) {
            int parent = (id - 1) / 2;
            if (heap[id].prio > heap[parent].prio) {
                std::swap(heap[id], heap[parent]);
                id = parent;
            }
            else {
                break;
            }
        }
    }

    void heapify(int id) {
        int size = heap.size();
        while (2 * id + 1 < size) {
            int lewo = 2 * id + 1;
            int prawo = 2 * id + 2;
            int max = lewo;

            if (prawo < size && heap[prawo].prio > heap[lewo].prio) {
                max = prawo;
            }

            if (heap[max].prio > heap[id].prio) {
                std::swap(heap[id], heap[max]);
                id = max;
            }
            else {
                break;
            }
        }
    }

public:
    void dodaj(int wart, int prio) override {
        heap.push_back({ wart, prio });
        heapifyUp(heap.size() - 1);
    }

    Element usun() override {
        Element maxElem = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            heapify(0);
        }
        return maxElem;
    }

    Element peek() const override {
        return heap[0];
    }

    void zmien(int wart, int nowePrio) override {
        for (size_t i = 0; i < heap.size(); ++i) {
            if (heap[i].wart == wart) {
                int oldPriority = heap[i].prio;
                heap[i].prio = nowePrio;

                if (nowePrio > oldPriority) {
                    heapifyUp(i);
                }
                else {
                    heapify(i);
                }
                return;
            }
        }
    }

    bool isEmpty() const override { return heap.empty(); }
    size_t size() const override { return heap.size(); }
};