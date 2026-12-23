#include "CSVWriter.h"

CSVWriter::CSVWriter(string filePath)
    : filePath_(filePath)
{
}

void CSVWriter::open()
{
    file_.open(filePath_);
}

void CSVWriter::write(list<string> row)
{
    if (!file_.is_open())
    {
        return;
    }

    bool first = true;
    list<string>::iterator it;
    for (it = row.begin(); it != row.end(); it++)
    {
        if (!first)
        {
            file_ << ", ";
        }
        file_ << *it;
        first = false;
    }
    file_ << std::endl;
}

void CSVWriter::close()
{
    if (file_.is_open())
    {
        file_.close();
    }
}

bool CSVWriter::isOpen()
{
    return file_.is_open();
}
