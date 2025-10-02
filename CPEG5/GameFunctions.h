#pragma once
#include <string>
#include <vector>
#include <utility> // for std::pair

class GameFunctions {
public:
    // Picks a question and answer from the provided lists using a random index.
    // The implementation is moved inline here to resolve LNK2001 errors.
    std::pair<std::string, std::string> pickQuestionAndAnswer(const std::vector<std::string>& questions,
        const std::vector<std::string>& answers,
        int randomIndex)
    {
        if (questions.empty() || answers.empty() || randomIndex < 0 ||
            static_cast<size_t>(randomIndex) >= questions.size() || static_cast<size_t>(randomIndex) >= answers.size()) {
            return { "", "" };
        }
        return { questions[randomIndex], answers[randomIndex] };
    }

    // Rolls a dice between min and max (inclusive)
    int rollDice(int min, int max);

    // Checks if user input matches the real answer (case-insensitive, trimmed)
    bool checkAnswer(const std::string& userInput, const std::string& realAnswer);
};
