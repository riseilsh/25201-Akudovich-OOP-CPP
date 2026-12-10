#include <gtest/gtest.h>
#include <list>
#include <string>
#include <vector>
#include "Parser.h"

static std::vector<std::string> toVector(const std::list<std::string>& words)
{
    return std::vector<std::string>(words.begin(), words.end());
}

TEST(Parser, SplitByWords)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("abc bca 123"));

    ASSERT_EQ(result.size(), 3u);
    ASSERT_EQ(result[0], "abc");
    ASSERT_EQ(result[1], "bca");
    ASSERT_EQ(result[2], "123");
}

TEST(Parser, AnyNonAlphanumericIsDelimiter)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("one,two;three.four!five-six"));

    ASSERT_EQ(result.size(), 6u);
    ASSERT_EQ(result[0], "one");
    ASSERT_EQ(result[1], "two");
    ASSERT_EQ(result[2], "three");
    ASSERT_EQ(result[3], "four");
    ASSERT_EQ(result[4], "five");
    ASSERT_EQ(result[5], "six");
}

TEST(Parser, TabIsDelimiter)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("a\tb"));

    ASSERT_EQ(result.size(), 2u);
    ASSERT_EQ(result[0], "a");
    ASSERT_EQ(result[1], "b");
}

TEST(Parser, ConsecutiveDelimitersDoNotCreateEmptyWords)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("a,,  b"));

    ASSERT_EQ(result.size(), 2u);
    ASSERT_EQ(result[0], "a");
    ASSERT_EQ(result[1], "b");
}

TEST(Parser, LeadingAndTrailingDelimiters)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("  ,hello!  "));

    ASSERT_EQ(result.size(), 1u);
    ASSERT_EQ(result[0], "hello");
}

TEST(Parser, LastWordWithoutDelimiterIsKept)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("end"));

    ASSERT_EQ(result.size(), 1u);
    ASSERT_EQ(result[0], "end");
}

TEST(Parser, EmptyLine)
{
    Parser parser;

    ASSERT_EQ(parser.parseLine("").size(), 0u);
}

TEST(Parser, OnlyDelimiters)
{
    Parser parser;

    ASSERT_EQ(parser.parseLine(" ,.;!?  ").size(), 0u);
}

TEST(Parser, DigitsArePartOfWords)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("Test1 test2 TEST1"));

    ASSERT_EQ(result.size(), 3u);
    ASSERT_EQ(result[0], "test1");
    ASSERT_EQ(result[1], "test2");
    ASSERT_EQ(result[2], "test1");
}

TEST(Parser, LatinIsLowercased)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("The CAT sAt"));

    ASSERT_EQ(result.size(), 3u);
    ASSERT_EQ(result[0], "the");
    ASSERT_EQ(result[1], "cat");
    ASSERT_EQ(result[2], "sat");
}

TEST(Parser, CyrillicIsLowercased)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("Кот КОТ кОт ЁЖ Яблоко"));

    ASSERT_EQ(result.size(), 5u);
    ASSERT_EQ(result[0], "кот");
    ASSERT_EQ(result[1], "кот");
    ASSERT_EQ(result[2], "кот");
    ASSERT_EQ(result[3], "ёж");
    ASSERT_EQ(result[4], "яблоко");
}

TEST(Parser, CyrillicAndLatinInOneLine)
{
    Parser parser;

    std::vector<std::string> result = toVector(parser.parseLine("Привет, World!"));

    ASSERT_EQ(result.size(), 2u);
    ASSERT_EQ(result[0], "привет");
    ASSERT_EQ(result[1], "world");
}
