//filelread.cpp


#include "pch.h"
#include "FileRead.h"
#include <fstream>
#include <sstream>
#include <vector>

// This function now handles quoted fields, allowing commas inside questions/answers.
std::vector<QA> FileRead::readQA(const std::string& filePath) {
    std::vector<QA> qaList;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        // In a GUI app, std::cerr is not visible.
        // A MessageBox or logging would be better here.
        return qaList;
    }
    std::string line;
    // Skip the header line (ID,Question,Answer)
    if (file.good()) {
        std::getline(file, line);
    }

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string id_str, question, answer;

        // 1. Get ID
        std::getline(ss, id_str, ',');

        // 2. Get Question (handles quotes)
        if (ss.peek() == '"') {
            ss.get(); // consume the opening quote
            std::getline(ss, question, '"');
            if (ss.peek() == ',') ss.get(); // consume the comma after the closing quote
        }
        else {
            std::getline(ss, question, ',');
        }

        // 3. Get Answer (handles quotes)
        if (ss.peek() == '"') {
            ss.get(); // consume the opening quote
            std::getline(ss, answer, '"');
        }
        else {
            std::getline(ss, answer); // read the rest of the line
        }

        // Trim potential carriage return at the end of the answer
        if (!answer.empty() && answer.back() == '\r') {
            answer.pop_back();
        }

        qaList.push_back({ question, answer });
    }
    file.close();
    return qaList;
}

std::vector<std::string> FileRead::getQuestions(const std::string& filePath) {
    std::vector<std::string> questions;
    auto qaList = readQA(filePath);
    for (const auto& qa : qaList) {
        questions.push_back(qa.question);
    }
    return questions;
}

std::vector<std::string> FileRead::getAnswers(const std::string& filePath) {
    std::vector<std::string> answers;
    auto qaList = readQA(filePath);
    for (const auto& qa : qaList) {
        answers.push_back(qa.answer);
    }
    return answers;
}

std::vector<std::string> FileRead::getAllQuestions(const std::vector<std::string>& filePaths) {
    std::vector<std::string> allQuestions;
    for (const auto& filePath : filePaths) {
        auto questions = getQuestions(filePath);
        allQuestions.insert(allQuestions.end(), questions.begin(), questions.end());
    }
    return allQuestions;
}

std::vector<std::string> FileRead::getAllAnswers(const std::vector<std::string>& filePaths) {
    std::vector<std::string> allAnswers;
    for (const auto& filePath : filePaths) {
        auto answers = getAnswers(filePath);
        allAnswers.insert(allAnswers.end(), answers.begin(), answers.end());
    }
    return allAnswers;
}

bool FileRead::addQA(const std::string& question, const std::string& answer, const std::string& filePath) {
    if (question.empty() || answer.empty()) return false;

    std::ifstream inFile(filePath);
    std::string line;
    int lastID = 0;
    if (inFile.is_open()) {
        std::getline(inFile, line); // Skip header
        while (std::getline(inFile, line)) {
            size_t comma_pos = line.find(',');
            if (comma_pos != std::string::npos) {
                try {
                    lastID = std::stoi(line.substr(0, comma_pos));
                }
                catch (...) { /* ignore parse errors */ }
            }
        }
        inFile.close();
    }

    std::ofstream outFile(filePath, std::ios::app);
    if (!outFile.is_open()) return false;

    // Quote fields if they contain commas
    std::string safe_question = (question.find(',') != std::string::npos) ? "\"" + question + "\"" : question;
    std::string safe_answer = (answer.find(',') != std::string::npos) ? "\"" + answer + "\"" : answer;

    outFile << (lastID + 1) << "," << safe_question << "," << safe_answer << "\n";
    outFile.close();
    return true;
}

bool FileRead::addMultipleQA(const std::vector<std::string>& questions, const std::vector<std::string>& answers, const std::string& filePath) {
    if (questions.size() != answers.size() || questions.empty()) return false;

    // This function can be simplified by calling addQA repeatedly.
    // While less efficient, it is safer and reuses code.
    bool success = true;
    for (size_t i = 0; i < questions.size(); ++i) {
        if (!addQA(questions[i], answers[i], filePath)) {
            success = false; // Log or handle this error
        }
    }
    return success;
}
