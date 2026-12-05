#ifndef TASK0_CSVWRITER_H
#define TASK0_CSVWRITER_H

#include <string>
#include "WordStatistics.h"

class CSVWriter
{
public:
    explicit CSVWriter(const std::string& fileName); //куда писать

    bool write(const WordStatistics& statistics) const; //записват таблицу

private:
    std::string fileName_;
};

#endif //TASK0_CSVWRITER_H
