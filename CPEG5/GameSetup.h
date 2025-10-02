//GameSetup.h


#pragma once
#include <string>
#include <vector>
#include <utility> // For std::pair
#include "FileRead.h"
#include "GameFunctions.h"

class GameSetup {
private:
    std::string playerName;
    int maxLives;
    int maxQuestions;
    int score;
    int livesLost;
    FileRead fileReader;
    GameFunctions gameFunctions;
    std::vector<std::string> categories;
    std::string lastQuestion;
    std::string lastAnswer;
    std::string lastCategory;

    // --- State persistence for the GUI ---
    std::vector<std::vector<std::string>> allQuestions;
    std::vector<std::vector<std::string>> allAnswers;
    std::vector<std::pair<int, int>> used; // pair: {category_index, question_index}

public:
    // Constructor
    GameSetup(const std::string& playerName, int maxLives, int maxQuestions);

    // --- Functions for GUI Interaction ---
    void initializeData(); // Loads all questions and answers from files.
    void rollAndAskQuestion(); // Rolls dice, selects a unique question, and updates member variables.
    bool checkUserAnswer(const std::string& userAnswer); // Checks answer and updates score/lives.
    bool isGameOver() const; // Checks if the game has reached a win/loss condition.
    void saveHighScore() const;
    void clearHighScores() const;

    // --- Accessors for GUI to display game state ---
    int getScore() const { return score; }
    int getLivesLeft() const { return maxLives - livesLost; }
    std::string getLastQuestion() const { return lastQuestion; }
    std::string getLastAnswer() const { return lastAnswer; }
    std::string getLastCategory() const { return lastCategory; }
};
