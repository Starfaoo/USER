#pragma once
#include <string>
#include <vector>

struct QA {
    std::string question;
    std::string answer;
};

class FileRead {
public:
    std::vector<QA> readQA(const std::string& filePath);
    std::vector<std::string> getQuestions(const std::string& filePath);
    std::vector<std::string> getAnswers(const std::string& filePath);
    std::vector<std::string> getAllQuestions(const std::vector<std::string>& filePaths);
    std::vector<std::string> getAllAnswers(const std::vector<std::string>& filePaths);
    bool addQA(const std::string& question, const std::string& answer, const std::string& filePath);
    bool addMultipleQA(const std::vector<std::string>& questions, const std::vector<std::string>& answers, const std::string& filePath);
};