#include "Rule.h"

Rule::Rule() {
    for (int i = 0; i < 9; i++) {
        birth[i] = false;
        survival[i] = false;
    }
    birth[3] = true;
    survival[2] = true;
    survival[3] = true;
}

bool Rule::parse(const string& text) {
    // сначала пишем во временные массивы, чтобы при ошибке не испортить правило
    bool newBirth[9] = {false};
    bool newSurvival[9] = {false};

    size_t slash = text.find('/');
    if (text.empty() || text[0] != 'B' || slash == string::npos ||
        slash + 1 >= text.size() || text[slash + 1] != 'S') {
        return false;
    }
    // цифры после B (до косой черты)
    for (size_t i = 1; i < slash; i++) {
        if (text[i] < '0' || text[i] > '8' || newBirth[text[i] - '0']) return false;
        newBirth[text[i] - '0'] = true;
    }
    // цифры после S (до конца строки)
    for (size_t i = slash + 2; i < text.size(); i++) {
        if (text[i] < '0' || text[i] > '8' || newSurvival[text[i] - '0']) return false;
        newSurvival[text[i] - '0'] = true;
    }
    for (int i = 0; i < 9; i++) {
        birth[i] = newBirth[i];
        survival[i] = newSurvival[i];
    }
    return true;
}

string Rule::toString() const {
    string result = "B";
    for (int i = 0; i < 9; i++) {
        if (birth[i]) result += char('0' + i);
    }
    result += "/S";
    for (int i = 0; i < 9; i++) {
        if (survival[i]) result += char('0' + i);
    }
    return result;
}

bool Rule::nextState(bool alive, int neighbours) const {
    if (alive) return survival[neighbours];
    return birth[neighbours];
}
