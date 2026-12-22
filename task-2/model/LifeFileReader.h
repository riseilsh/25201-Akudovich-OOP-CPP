#ifndef LIFEFILEREADER_H
#define LIFEFILEREADER_H

#include <string>
#include <vector>
#include "Universe.h"

using std::string;
using std::vector;

// Чтение вселенной из файла Life 1.06
class LifeFileReader {
public:
    // false - критическая ошибка (текст в error). Некритичные - в warnings.
    bool load(const string& fileName, Universe& universe,
              vector<string>& warnings, string& error) const;
};

#endif
