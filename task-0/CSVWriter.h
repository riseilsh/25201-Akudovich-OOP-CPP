#ifndef TASK0_CSVWRITER_H
#define TASK0_CSVWRITER_H

#include <fstream>
#include <list>
#include <string>

using std::string;
using std::list;

class CSVWriter
{
public:
    CSVWriter(string filePath);

    void open();
    void write(list<string> row);
    void close();
    bool isOpen();

private:
    string filePath_;
    std::ofstream file_;
};

#endif //TASK0_CSVWRITER_H
