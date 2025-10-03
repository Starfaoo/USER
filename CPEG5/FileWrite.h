#pragma once
#include <string>
#include <vector>

class FileWrite {
public:
    // Append a single question (id,question,answer). Returns true on success.
    static bool addQuestion(const std::string& path, const std::string& question, const std::string& answer);

    // Append many questions (questions.size() must equal answers.size()).
    static bool addMultiple(const std::string& path,
        const std::vector<std::string>& questions,
        const std::vector<std::string>& answers);

    // Read the last non-empty data row. Returns true if found and fills outId/outQuestion/outAnswer.
    static bool readLastRow(const std::string& path, int& outId, std::string& outQuestion, std::string& outAnswer);
};
