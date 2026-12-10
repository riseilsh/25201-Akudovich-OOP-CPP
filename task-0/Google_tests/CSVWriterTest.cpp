#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <list>
#include <sstream>
#include <string>
#include "CSVWriter.h"

class CSVWriterTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        fileName = "csv_writer_test.csv";
    }

    void TearDown() override
    {
        std::remove(fileName.c_str());
    }

    std::string readFile()
    {
        std::ifstream in(fileName);
        std::stringstream buffer;
        buffer << in.rdbuf();
        return buffer.str();
    }

    std::string fileName;
};

TEST_F(CSVWriterTest, OpenCreatesFile)
{
    CSVWriter writer(fileName);

    writer.open();

    ASSERT_TRUE(writer.isOpen());
    writer.close();
    std::ifstream in(fileName);
    ASSERT_TRUE(in.is_open());
}

TEST_F(CSVWriterTest, CloseClosesFile)
{
    CSVWriter writer(fileName);
    writer.open();

    writer.close();

    ASSERT_FALSE(writer.isOpen());
}

TEST_F(CSVWriterTest, OpenInMissingDirectoryFails)
{
    CSVWriter writer("no_such_dir_12345/out.csv");

    writer.open();

    ASSERT_FALSE(writer.isOpen());
}

TEST_F(CSVWriterTest, WritesOneRow)
{
    CSVWriter writer(fileName);
    writer.open();
    std::list<std::string> row;
    row.push_back("Word");
    row.push_back("Count");
    row.push_back("Frequency (%)");

    writer.write(row);
    writer.close();

    ASSERT_EQ(readFile(), "Word, Count, Frequency (%)\n");
}

TEST_F(CSVWriterTest, WritesSeveralRows)
{
    CSVWriter writer(fileName);
    writer.open();
    std::list<std::string> header;
    header.push_back("Word");
    header.push_back("Count");
    std::list<std::string> row;
    row.push_back("the");
    row.push_back("3");

    writer.write(header);
    writer.write(row);
    writer.close();

    ASSERT_EQ(readFile(), "Word, Count\nthe, 3\n");
}

TEST_F(CSVWriterTest, SingleColumnRowHasNoSeparator)
{
    CSVWriter writer(fileName);
    writer.open();
    std::list<std::string> row;
    row.push_back("abc");

    writer.write(row);
    writer.close();

    ASSERT_EQ(readFile(), "abc\n");
}

TEST_F(CSVWriterTest, EmptyRowIsEmptyLine)
{
    CSVWriter writer(fileName);
    writer.open();
    std::list<std::string> row;

    writer.write(row);
    writer.close();

    ASSERT_EQ(readFile(), "\n");
}

TEST_F(CSVWriterTest, WriteWithoutOpenDoesNothing)
{
    CSVWriter writer(fileName);
    std::list<std::string> row;
    row.push_back("abc");

    writer.write(row);

    ASSERT_FALSE(writer.isOpen());
    std::ifstream in(fileName);
    ASSERT_FALSE(in.is_open());
}

TEST_F(CSVWriterTest, OpenOverwritesOldContent)
{
    {
        std::ofstream out(fileName);
        out << "old content\n";
    }
    CSVWriter writer(fileName);
    writer.open();
    std::list<std::string> row;
    row.push_back("new");

    writer.write(row);
    writer.close();

    ASSERT_EQ(readFile(), "new\n");
}
