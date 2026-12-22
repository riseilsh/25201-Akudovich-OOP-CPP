#include "LifeFileReader.h"
#include <fstream>
#include <sstream>

// есть ли в строке что-то кроме пробелов
static bool hasExtra(std::istringstream& stream) {
    string rest;
    return static_cast<bool>(stream >> rest);
}

bool LifeFileReader::load(const string& fileName, Universe& universe,
                    vector<string>& warnings, string& error) const {
    std::ifstream file(fileName);
    if (!file) {
        error = "cannot open file " + fileName;
        return false;
    }
    string line;
    if (!std::getline(file, line) || line.rfind("#Life 1.06", 0) != 0) {
        error = "first line must be '#Life 1.06'";
        return false;
    }

    Universe result;  // собираем отдельно, чтобы при ошибке не менять universe
    bool hasName = false;
    bool hasRule = false;
    bool hasCells = false;
    int number = 1;

    while (std::getline(file, line)) {
        number++;
        // файлы из Windows имеют лишний символ '\r' в конце строки
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        string where = "line " + std::to_string(number) + ": ";

        if (line.rfind("#N ", 0) == 0) {
            result.setName(line.substr(3));
            hasName = true;
        } else if (line.rfind("#R ", 0) == 0) {
            Rule rule;
            if (rule.parse(line.substr(3))) {
                result.setRule(rule);
                hasRule = true;
            } else {
                warnings.push_back(where + "bad rule, expected Bx/Sy");
            }
        } else if (line.rfind("#S ", 0) == 0) {
            // наше расширение формата: размер поля "#S ширина высота"
            std::istringstream stream(line.substr(3));
            int w = 0;
            int h = 0;
            if (hasCells || !(stream >> w >> h) || hasExtra(stream) ||
                w < 1 || h < 1 || w > 1000 || h > 1000) {
                warnings.push_back(where + "bad size (1..1000, before cells), ignored");
            } else {
                result.resize(w, h);
            }
        } else if (line[0] == '#') {
            warnings.push_back(where + "unknown comment, ignored");
        } else {
            std::istringstream stream(line);
            int x = 0;
            int y = 0;
            if (!(stream >> x >> y) || hasExtra(stream)) {
                error = where + "expected two integers 'x y'";
                return false;
            }
            if (result.isAlive(x, y)) warnings.push_back(where + "duplicate cell");
            result.setAlive(x, y, true);
            hasCells = true;
        }
    }
    if (!hasName) warnings.push_back("no universe name, using 'Unnamed'");
    if (!hasRule) warnings.push_back("no valid rule, using B3/S23");
    universe = result;
    return true;
}
