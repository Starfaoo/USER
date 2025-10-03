#include "FileRead.h"
#include "Delete.h"
#include "GameFunctions.h"
#include "GameSetup.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // Add this at the top

void printQuestions(const std::vector<std::string>& questions) {
    for (size_t i = 0; i < questions.size(); ++i) {
        std::cout << i << ": " << questions[i] << std::endl;
    }
}

void printAnswers(const std::vector<std::string>& answers) {
    for (size_t i = 0; i < answers.size(); ++i) {
        std::cout << i << ": " << answers[i] << std::endl;
    }
}

int main() {
    FileRead fileReader;
    int menu;
    std::cout << "Choose option:\n";
    std::cout << "1. Display specific question/answer from single file\n";
    std::cout << "2. Display all questions/answers from single file\n";
    std::cout << "3. Display all questions/answers from multiple files\n";
    std::cout << "4. Display specific row from multiple files\n";
    std::cout << "5. Add a single question/answer to a file\n";
    std::cout << "6. Add multiple questions/answers to a file\n";
    std::cout << "7. Delete a row from a file\n";
    std::cout << "8. Play the game\n";
    std::cout << "9. Play the game\n";
    std::cout << "Enter choice: ";
    std::cin >> menu;

    if (menu == 1) {
        std::string fileName;
        int row, choice;
        std::cout << "Enter CSV file name: ";
        std::cin >> fileName;
        std::cout << "Enter row number (starting from 0): ";
        std::cin >> row;
        std::cout << "1. Question\n2. Answer\n3. Both\nEnter choice: ";
        std::cin >> choice;
        std::vector<QA> qaList = fileReader.readQA(fileName);
        if (row >= 0 && row < qaList.size()) {
            if (choice == 1) std::cout << "Q: " << qaList[row].question << std::endl;
            else if (choice == 2) std::cout << "A: " << qaList[row].answer << std::endl;
            else if (choice == 3) {
                std::cout << "Q: " << qaList[row].question << std::endl;
                std::cout << "A: " << qaList[row].answer << std::endl;
            } else std::cout << "Invalid choice." << std::endl;
        } else std::cout << "Invalid row number." << std::endl;
    }
    else if (menu == 2) {
        std::string fileName;
        int choice;
        std::cout << "Enter CSV file name: ";
        std::cin >> fileName;
        std::cout << "1. Questions\n2. Answers\n3. Both\nEnter choice: ";
        std::cin >> choice;
        if (choice == 1) printQuestions(fileReader.getQuestions(fileName));
        else if (choice == 2) printAnswers(fileReader.getAnswers(fileName));
        else if (choice == 3) {
            auto qaList = fileReader.readQA(fileName);
            for (size_t i = 0; i < qaList.size(); ++i) {
                std::cout << i << ": Q: " << qaList[i].question << " | A: " << qaList[i].answer << std::endl;
            }
        } else std::cout << "Invalid choice." << std::endl;
    }
    else if (menu == 3) {
        int numFiles, choice;
        std::cout << "How many files? ";
        std::cin >> numFiles;
        std::vector<std::string> files(numFiles);
        for (int i = 0; i < numFiles; ++i) {
            std::cout << "Enter file " << i+1 << ": ";
            std::cin >> files[i];
        }
        std::cout << "1. Questions\n2. Answers\n3. Both\nEnter choice: ";
        std::cin >> choice;
        if (choice == 1) printQuestions(fileReader.getAllQuestions(files));
        else if (choice == 2) printAnswers(fileReader.getAllAnswers(files));
        else if (choice == 3) {
            for (const auto& file : files) {
                auto qaList = fileReader.readQA(file);
                std::cout << "File: " << file << std::endl;
                for (size_t i = 0; i < qaList.size(); ++i) {
                    std::cout << i << ": Q: " << qaList[i].question << " | A: " << qaList[i].answer << std::endl;
                }
            }
        } else std::cout << "Invalid choice." << std::endl;
    }
    else if (menu == 4) {
        int numFiles, choice;
        std::cout << "How many files? ";
        std::cin >> numFiles;
        std::vector<std::string> files(numFiles);
        std::vector<int> rows(numFiles);
        for (int i = 0; i < numFiles; ++i) {
            std::cout << "Enter file " << i+1 << ": ";
            std::cin >> files[i];
            std::cout << "Enter row number for " << files[i] << " (starting from 0): ";
            std::cin >> rows[i];
        }
        std::cout << "1. Question\n2. Answer\n3. Both\nEnter choice: ";
        std::cin >> choice;
        for (int i = 0; i < numFiles; ++i) {
            auto qaList = fileReader.readQA(files[i]);
            std::cout << "File: " << files[i] << std::endl;
            int row = rows[i];
            if (row >= 0 && row < qaList.size()) {
                if (choice == 1) std::cout << "Q: " << qaList[row].question << std::endl;
                else if (choice == 2) std::cout << "A: " << qaList[row].answer << std::endl;
                else if (choice == 3) {
                    std::cout << "Q: " << qaList[row].question << std::endl;
                    std::cout << "A: " << qaList[row].answer << std::endl;
                } else std::cout << "Invalid choice." << std::endl;
            } else std::cout << "Invalid row number." << std::endl;
        }
    }
    else if (menu == 5) {
        std::string fileName, question, answer;
        std::cout << "Enter CSV file name: ";
        std::cin >> fileName;
        std::cin.ignore(); // Clear newline
        std::cout << "Enter question: ";
        std::getline(std::cin, question);
        std::cout << "Enter answer: ";
        std::getline(std::cin, answer);
        if (fileReader.addQA(question, answer, fileName))
            std::cout << "Question added successfully.\n";
        else
            std::cout << "Failed to add question.\n";
    }
    else if (menu == 6) {
        std::string fileName;
        int count;
        std::cout << "Enter CSV file name: ";
        std::cin >> fileName;
        std::cout << "How many questions to add? ";
        std::cin >> count;
        std::cin.ignore(); // Clear newline
        std::vector<std::string> questions(count), answers(count);
        for (int i = 0; i < count; ++i) {
            std::cout << "Enter question " << i+1 << ": ";
            std::getline(std::cin, questions[i]);
            std::cout << "Enter answer " << i+1 << ": ";
            std::getline(std::cin, answers[i]);
        }
        if (fileReader.addMultipleQA(questions, answers, fileName))
            std::cout << "Questions added successfully.\n";
        else
            std::cout << "Failed to add questions.\n";
    }
    else if (menu == 7) {
        std::string fileName;
        int rowID;
        std::cout << "Enter CSV file name: ";
        std::cin >> fileName;
        std::cout << "Enter Row ID to delete: ";
        std::cin >> rowID;
        Delete del;
        if (del.deleteRow(rowID, fileName))
            std::cout << "Row deleted successfully.\n";
        else
            std::cout << "Row not found or could not be deleted.\n";
    }
    else if (menu == 8) {
        GameFunctions gf;
        std::vector<std::string> categories = {
            "movie.csv", "sport.csv", "science.csv", "history.csv", "geography.csv", "extra.csv"
        };
        int maxQuestions = 10, lives = 3, correct = 0, wrong = 0;
        std::cout << "Set max questions: "; std::cin >> maxQuestions;
        std::cout << "Set max lives: "; std::cin >> lives;

        std::vector<std::vector<std::string>> allQuestions, allAnswers;
        for (const auto& file : categories) {
            allQuestions.push_back(fileReader.getQuestions(file));
            allAnswers.push_back(fileReader.getAnswers(file));
        }

        std::vector<std::pair<int, int>> used; // category, index

        while (correct < maxQuestions && wrong < lives) {
            std::cout << "\nType 'roll' to roll the dice: ";
            std::string rollInput; std::cin >> rollInput;
            if (rollInput != "roll") continue;

            int catIdx = gf.rollDice(1, categories.size()) - 1;
            auto& qs = allQuestions[catIdx];
            auto& as = allAnswers[catIdx];

            if (qs.empty()) {
                std::cout << "No questions in this category. Skipping.\n";
                continue;
            }
            int qIdx = -1;
            int attempts = 0;
            do {
                qIdx = gf.rollDice(0, qs.size() - 1);
                attempts++;
            } while (std::find(used.begin(), used.end(), std::make_pair(catIdx, qIdx)) != used.end() && attempts < qs.size());
            if (std::find(used.begin(), used.end(), std::make_pair(catIdx, qIdx)) != used.end()) {
                std::cout << "No unused questions left in this category. Skipping.\n";
                continue;
            }

            used.push_back({catIdx, qIdx});
            std::cout << "Category: " << categories[catIdx] << "\n";
            std::cout << "Question: " << qs[qIdx] << "\nYour answer: ";
            std::string userAns;
            std::cin.ignore();
            std::getline(std::cin, userAns);

            if (gf.checkAnswer(userAns, as[qIdx])) {
                std::cout << "Correct!\n";
                ++correct;
            } else {
                std::cout << "Wrong! Correct answer: " << as[qIdx] << "\n";
                ++wrong;
            }
            std::cout << "Score: " << correct << " | Lives left: " << (lives - wrong) << "\n";
        }
        if (correct == maxQuestions) std::cout << "Congratulations! You won!\n";
        else std::cout << "Game over! You lost.\n";
    }
    else if (menu == 9) {
        std::string name;
        int lives, questions;
        std::cout << "Welcome to Trivial Pursuit!\n";
        std::cout << "Enter your name: ";
        std::cin >> name;
        std::cout << "Set max lives: ";
        std::cin >> lives;
        std::cout << "Set max correct questions: ";
        std::cin >> questions;

        GameSetup game(name, lives, questions);
        game.start();
    }
    else {
        std::cout << "Invalid menu choice." << std::endl;
    }

    return 0;
}