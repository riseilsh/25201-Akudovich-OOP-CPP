#ifndef TASK0_CSVWRITER_H
#define TASK0_CSVWRITER_H

#include <fstream>
#include <string>
#include "WordStatistics.h"

using std::string;

class CSVWriter
{
public:
    CSVWriter(string filePath);

    void open();
    void write(const WordStatistics& statistics);
    void close();
    bool isOpen();

private:
    string filePath_;
    std::ofstream file_;
};

#endif //TASK0_CSVWRITER_H
