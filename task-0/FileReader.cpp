#include "FileReader.h"
#include <cstdio>

FileReader::FileReader(string filePath)
    : filePath_(filePath)
{
}

void FileReader::open()
{
    file_.open(filePath_);
}

string FileReader::next()
{
    string line;
    std::getline(file_, line);
    return line;
}

bool FileReader::hasNext()
{
    return file_.peek() != EOF;
}

void FileReader::close()
{
    file_.close();
}

void FileReader::reset()
{
    file_.clear();
    file_.seekg(0); //каретку в начало
}

bool FileReader::isOpen()
{
    return file_.is_open();
}
