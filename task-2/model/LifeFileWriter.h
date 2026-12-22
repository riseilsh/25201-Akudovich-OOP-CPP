#ifndef LIFEFILEWRITER_H
#define LIFEFILEWRITER_H

#include <string>
#include "Universe.h"

using std::string;

// Запись вселенной в файл Life 1.06
class LifeFileWriter {
public:
    bool save(const string& fileName, const Universe& universe, string& error) const;
};

#endif
