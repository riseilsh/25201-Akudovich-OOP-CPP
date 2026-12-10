#ifndef TASK0_FILEREADER_H
#define TASK0_FILEREADER_H

#include <fstream>
#include <string>

using std::string;

class FileReader
{
public:
    FileReader(string filePath);

    void open();
    string next();
    bool hasNext();
    void close();
    void reset();
    bool isOpen();

private:
    string filePath_;
    std::ifstream file_;
};

#endif //TASK0_FILEREADER_H
