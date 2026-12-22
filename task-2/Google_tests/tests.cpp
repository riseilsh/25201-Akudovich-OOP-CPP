#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include "controller/CommandParser.h"
#include "model/LifeFileReader.h"
#include "model/LifeFileWriter.h"

TEST(RuleTest, ParsesCorrectRule) {
    Rule rule;
    ASSERT_TRUE(rule.parse("B36/S23"));
    ASSERT_EQ(rule.toString(), "B36/S23");
}

TEST(RuleTest, RejectsWrongRule) {
    Rule rule;
    ASSERT_FALSE(rule.parse("B9/S23"));
    ASSERT_FALSE(rule.parse("B33/S2"));
    ASSERT_FALSE(rule.parse("S23/B3"));
    ASSERT_EQ(rule.toString(), "B3/S23");  // не изменилось
}

// мигалка: горизонтальная линия становится вертикальной
TEST(UniverseTest, BlinkerRotates) {
    Universe u(5, 5);
    for (int x = 1; x <= 3; x++) u.setAlive(x, 2, true);
    u.tick();
    ASSERT_TRUE(u.isAlive(2, 1));
    ASSERT_TRUE(u.isAlive(2, 3));
    ASSERT_FALSE(u.isAlive(1, 2));
    ASSERT_EQ(u.getIteration(), 1);
}

// мигалка на верхней границе: проверяем "заворачивание"
TEST(UniverseTest, FieldIsTorus) {
    Universe u(5, 5);
    u.setAlive(-1, 0, true);
    u.setAlive(0, 0, true);
    u.setAlive(1, 0, true);
    u.tick();
    ASSERT_TRUE(u.isAlive(0, 4));
    ASSERT_TRUE(u.isAlive(0, 1));
}

TEST(LifeFileTest, SaveAndLoad) {
    Universe u(10, 8);
    u.setName("Test");
    u.setAlive(3, 4, true);
    LifeFileWriter writer;
    LifeFileReader reader;
    string error;
    std::vector<string> warnings;
    ASSERT_TRUE(writer.save("test.life", u, error));
    Universe loaded;
    ASSERT_TRUE(reader.load("test.life", loaded, warnings, error));
    ASSERT_EQ(loaded.getName(), "Test");
    ASSERT_EQ(loaded.getWidth(), 10);
    ASSERT_TRUE(loaded.isAlive(3, 4));
    ASSERT_TRUE(warnings.empty());
    std::remove("test.life");
}

TEST(LifeFileTest, WarnsAboutDuplicates) {
    std::ofstream("dup.life") << "#Life 1.06\n1 1\n1 1\n";
    LifeFileReader reader;
    Universe u;
    string error;
    std::vector<string> warnings;
    ASSERT_TRUE(reader.load("dup.life", u, warnings, error));
    ASSERT_EQ(warnings.size(), 3u);  // дубликат, нет имени, нет правила
    std::remove("dup.life");
}

TEST(CommandParserTest, ParsesTickAndWrongInput) {
    CommandParser parser;
    ASSERT_EQ(parser.parse("t 5").getCount(), 5);
    ASSERT_EQ(parser.parse("tick").getCount(), 1);
    ASSERT_TRUE(parser.parse("t -1").getType() == CommandType::Wrong);
}
