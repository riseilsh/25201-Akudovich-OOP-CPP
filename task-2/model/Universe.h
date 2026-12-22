#ifndef UNIVERSE_H
#define UNIVERSE_H

#include <string>
#include <vector>
#include "Rule.h"

using std::string;
using std::vector;

// Вселенная: имя, правило, поле и номер итерации
class Universe {
public:
    Universe(int width = 40, int height = 20);

    void resize(int newWidth, int newHeight);  // очищает поле
    int getWidth() const;
    int getHeight() const;
    int getIteration() const;
    string getName() const;
    void setName(const string& newName);
    Rule getRule() const;
    void setRule(const Rule& newRule);

    // координаты "заворачиваются" (поле - тор)
    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool value);

    void tick(int n = 1);  // посчитать n поколений

private:
    int index(int x, int y) const;
    int countNeighbours(int x, int y) const;

    int width;
    int height;
    int iteration;
    string name;
    Rule rule;
    vector<bool> cells;  // поле построчно: width * height клеток
};

#endif
