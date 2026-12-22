#include "LifeFileWriter.h"
#include <fstream>

bool LifeFileWriter::save(const string& fileName, const Universe& universe, string& error) const {
    std::ofstream file(fileName);
    if (!file) {
        error = "cannot write file " + fileName;
        return false;
    }
    file << "#Life 1.06\n";
    file << "#N " << universe.getName() << "\n";
    file << "#R " << universe.getRule().toString() << "\n";
    file << "#S " << universe.getWidth() << " " << universe.getHeight() << "\n";
    for (int y = 0; y < universe.getHeight(); y++) {
        for (int x = 0; x < universe.getWidth(); x++) {
            if (universe.isAlive(x, y)) file << x << " " << y << "\n";
        }
    }
    file.close();
    if (!file) {
        error = "error while writing " + fileName;
        return false;
    }
    return true;
}
