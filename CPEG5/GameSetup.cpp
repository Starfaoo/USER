//GameSetup.cpp

#include "pch.h"
#include "GameSetup.h"
#include "FileRead.h" // Ensures the FileRead class is defined
#include <algorithm>
#include <vector>
#include <fstream>
#include <ctime>
#include <iomanip>


GameSetup::GameSetup(const std::string& name, int lives, int questions)
    : playerName(name), maxLives(lives), maxQuestions(questions), score(0), livesLost(0)
{
    // Define the categories (CSV files)
    categories = {
        "movie.csv", "sport.csv", "science.csv", "history.csv", "geography.csv", "extra.csv"
    };
}

// Loads all question and answer data from the category files.
void GameSetup::initializeData() {
    // Clear any previous data
    allQuestions.clear();
    allAnswers.clear();
    used.clear();

    for (const auto& file : categories) {
        allQuestions.push_back(fileReader.getQuestions(file));
        allAnswers.push_back(fileReader.getAnswers(file));
    }
}

// Selects a new, random, unused question and updates the lastQuestion/Answer/Category members.
void GameSetup::rollAndAskQuestion() {
    if (isGameOver()) {
        lastQuestion = "Game Over. No more questions available.";
        lastAnswer = "";
        lastCategory = "";
        return;
    }

    int catIdx;
    int qIdx;
    std::pair<int, int> currentQuestionPair;
    bool found_new_question = false;
    int attempts = 0; // Safety break to prevent infinite loops

    while (!found_new_question && attempts < 1000) {
        // Roll for a category that is not empty
        do {
            catIdx = gameFunctions.rollDice(0, static_cast<int>(categories.size()) - 1);
        } while (allQuestions[catIdx].empty());

        // Roll for a question within that category
        qIdx = gameFunctions.rollDice(0, static_cast<int>(allQuestions[catIdx].size()) - 1);
        currentQuestionPair = { catIdx, qIdx };

        // Check if the question has already been used
        if (std::find(used.begin(), used.end(), currentQuestionPair) == used.end()) {
            found_new_question = true;
            used.push_back(currentQuestionPair); // Mark as used
        }
        attempts++;
    }

    if (found_new_question) {
        lastQuestion = allQuestions[catIdx][qIdx];
        lastAnswer = allAnswers[catIdx][qIdx];
        lastCategory = categories[catIdx];
    }
    else {
        // This case should be rare, but handles running out of questions
        lastQuestion = "All questions have been asked!";
        lastAnswer = "";
        lastCategory = "Game Over";
    }
}

// Checks the user's answer against the correct answer.
bool GameSetup::checkUserAnswer(const std::string& userAnswer) {
    if (gameFunctions.checkAnswer(userAnswer, lastAnswer)) {
        score++;
        return true;
    }
    else {
        livesLost++;
        return false;
    }
}

// Determines if the game should end.
bool GameSetup::isGameOver() const {
    if (score >= maxQuestions || livesLost >= maxLives) {
        return true;
    }

    // Check if all available questions have been used
    size_t totalAvailableQuestions = 0;
    for (const auto& qs : allQuestions) {
        totalAvailableQuestions += qs.size();
    }
    return used.size() >= totalAvailableQuestions && totalAvailableQuestions > 0;
}



void GameSetup::saveHighScore() const {
    std::ofstream file("highscores.csv", std::ios::app); // append mode
    if (file.is_open()) {
       
        // Optional: add timestamp
        std::time_t now = std::time(nullptr);
        std::tm localTime;
        localtime_s(&localTime, &now);   // ✅ safe version

        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &localTime);

        file << playerName << "," << score << "," << maxLives - livesLost
             << "," << buf << "\n";
        file.close();
    }
}

void GameSetup::clearHighScores() const {
    std::ofstream file("highscores.csv", std::ios::trunc); // truncate clears the file
    file.close();
}

