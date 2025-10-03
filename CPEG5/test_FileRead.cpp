#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"
#include "FileRead.h"
#include <fstream>

// Helper: create a test CSV file
void createTestCSV(const std::string& filename) {
    std::ofstream file(filename);
    file << "ID,Question,Answer\n";
    file << "1,What is 2+2?,4\n";
    file << "2,What is the capital of France?,Paris\n";
    file.close();
}

TEST_CASE("Read questions from one file") {
    createTestCSV("test1.csv");
    FileRead fr;
    auto questions = fr.getQuestions("test1.csv");
    REQUIRE(questions.size() == 2);
    REQUIRE(questions[0] == "What is 2+2?");
    REQUIRE(questions[1] == "What is the capital of France?");
}

TEST_CASE("Read answers from one file") {
    createTestCSV("test2.csv");
    FileRead fr;
    auto answers = fr.getAnswers("test2.csv");
    REQUIRE(answers.size() == 2);
    REQUIRE(answers[0] == "4");
    REQUIRE(answers[1] == "Paris");
}

TEST_CASE("Read answers from multiple files") {
    createTestCSV("test3.csv");
    createTestCSV("test4.csv");
    FileRead fr;
    std::vector<std::string> files = {"test3.csv", "test4.csv"};
    auto answers = fr.getAllAnswers(files);
    REQUIRE(answers.size() == 4);
}

TEST_CASE("Read specific question in a file") {
    createTestCSV("test5.csv");
    FileRead fr;
    auto questions = fr.getQuestions("test5.csv");
    REQUIRE(questions[1] == "What is the capital of France?");
}

TEST_CASE("Read all questions from multiple files") {
    createTestCSV("test6.csv");
    createTestCSV("test7.csv");
    FileRead fr;
    std::vector<std::string> files = {"test6.csv", "test7.csv"};
    auto questions = fr.getAllQuestions(files);
    REQUIRE(questions.size() == 4);
}