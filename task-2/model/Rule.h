#ifndef RULE_H
#define RULE_H

#include <string>

using std::string;

// Правило перехода вида B3/S23
class Rule {
public:
    Rule();                              // по умолчанию классическое B3/S23
    bool parse(const string& text);      // false, если строка неправильная
    string toString() const;
    // будет ли клетка жить на следующем шаге
    bool nextState(bool alive, int neighbours) const;

private:
    bool birth[9];     // birth[n] == true: клетка рождается при n соседях
    bool survival[9];  // survival[n] == true: клетка выживает при n соседях
};

#endif
