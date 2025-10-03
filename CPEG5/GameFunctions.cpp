#include "pch.h"
#include "GameFunctions.h"
#include <random>
#include <algorithm>
#include <cctype>
#include <string>

// The definition for pickQuestionAndAnswer has been removed from this file
// because it is now implemented inline in GameFunctions.h to fix LNK2001.

// Rolls a dice between min and max (inclusive)
int GameFunctions::rollDice(int min, int max) {
    if (min > max) {
        // Handle invalid range
        return min;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(min, max);
    return distrib(gen);
}

// Helper to trim leading/trailing whitespace and convert to lowercase
static std::string normalize(const std::string& str) {
    std::string s = str;
    // Trim from start
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
        }));
    // Trim from end
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
        }).base(), s.end());
    // Convert to lower case
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

// Checks if user input matches the real answer (case-insensitive, trimmed)
bool GameFunctions::checkAnswer(const std::string& userInput, const std::string& realAnswer) {
    return normalize(userInput) == normalize(realAnswer);
}
