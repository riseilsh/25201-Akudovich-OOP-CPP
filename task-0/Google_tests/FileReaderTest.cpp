#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <string>
#include "FileReader.h"

class FileReaderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        fileName = "file_reader_test.txt";
    }

    void TearDown() override
    {
        std::remove(fileName.c_str());
    }

    void createFile(std::string content)
    {
        std::ofstream out(fileName);
        out << content;
    }

    std::string fileName;
};

TEST_F(FileReaderTest, OpenExistingFile)
{
    createFile("abc\n");
    FileReader reader(fileName);

    reader.open();

    ASSERT_TRUE(reader.isOpen());
    reader.close();
}

TEST_F(FileReaderTest, CloseClosesFile)
{
    createFile("abc\n");
    FileReader reader(fileName);
    reader.open();

    reader.close();

    ASSERT_FALSE(reader.isOpen());
}

TEST_F(FileReaderTest, OpenMissingFile)
{
    FileReader reader("no_such_file_12345.txt");

    reader.open();

    ASSERT_FALSE(reader.isOpen());
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, ReadsLinesInOrder)
{
    createFile("first\nsecond\nthird\n");
    FileReader reader(fileName);
    reader.open();

    ASSERT_TRUE(reader.hasNext());
    ASSERT_EQ(reader.next(), "first");
    ASSERT_TRUE(reader.hasNext());
    ASSERT_EQ(reader.next(), "second");
    ASSERT_TRUE(reader.hasNext());
    ASSERT_EQ(reader.next(), "third");
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, LastLineWithoutNewline)
{
    createFile("one\ntwo");
    FileReader reader(fileName);
    reader.open();

    ASSERT_EQ(reader.next(), "one");
    ASSERT_TRUE(reader.hasNext());
    ASSERT_EQ(reader.next(), "two");
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, EmptyFileHasNoLines)
{
    createFile("");
    FileReader reader(fileName);
    reader.open();

    ASSERT_TRUE(reader.isOpen());
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, EmptyLinesAreLines)
{
    createFile("a\n\nb\n");
    FileReader reader(fileName);
    reader.open();

    ASSERT_EQ(reader.next(), "a");
    ASSERT_EQ(reader.next(), "");
    ASSERT_EQ(reader.next(), "b");
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, ResetAfterReadingEverything)
{
    createFile("first\nsecond\n");
    FileReader reader(fileName);
    reader.open();
    reader.next();
    reader.next();
    ASSERT_FALSE(reader.hasNext());

    reader.reset();

    ASSERT_TRUE(reader.hasNext());
    ASSERT_EQ(reader.next(), "first");
    ASSERT_EQ(reader.next(), "second");
    ASSERT_FALSE(reader.hasNext());
}

TEST_F(FileReaderTest, ResetAfterReadingOneLine)
{
    createFile("first\nsecond\n");
    FileReader reader(fileName);
    reader.open();
    reader.next();

    reader.reset();

    ASSERT_EQ(reader.next(), "first");
}
