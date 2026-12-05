#ifndef TASK0_FILEREADER_H
#define TASK0_FILEREADER_H

#include <list>
#include <string>

class FileReader
{
public:
    explicit FileReader(const std::string& fileName); //имя файла принимаем

    bool read(std::list<std::string>& lines) const; //заполняем строчками

private:
    std::string fileName_;
};

#endif //TASK0_FILEREADER_H
