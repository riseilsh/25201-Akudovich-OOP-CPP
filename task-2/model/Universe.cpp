#include "Universe.h"

Universe::Universe(int width, int height) : iteration(0), name("Unnamed") {
    resize(width, height);
}

void Universe::resize(int newWidth, int newHeight) {
    width = newWidth;
    height = newHeight;
    cells.assign(width * height, false);
}

int Universe::getWidth() const { return width; }
int Universe::getHeight() const { return height; }
int Universe::getIteration() const { return iteration; }
string Universe::getName() const { return name; }
void Universe::setName(const string& newName) { name = newName; }
Rule Universe::getRule() const { return rule; }
void Universe::setRule(const Rule& newRule) { rule = newRule; }

int Universe::index(int x, int y) const {
    // в C++ остаток от отрицательного числа отрицательный, поэтому + width
    int wrappedX = (x % width + width) % width;
    int wrappedY = (y % height + height) % height;
    return wrappedY * width + wrappedX;
}

bool Universe::isAlive(int x, int y) const { return cells[index(x, y)]; }

void Universe::setAlive(int x, int y, bool value) { cells[index(x, y)] = value; }

int Universe::countNeighbours(int x, int y) const {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;  // саму клетку не считаем
            if (isAlive(x + dx, y + dy)) count++;
        }
    }
    return count;
}

void Universe::tick(int n) {
    for (int step = 0; step < n; step++) {
        // новое поколение считаем в отдельный массив, чтобы не портить старое
        vector<bool> next(cells.size());
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                next[index(x, y)] = rule.nextState(isAlive(x, y), countNeighbours(x, y));
            }
        }
        cells = next;
        iteration++;
    }
}
