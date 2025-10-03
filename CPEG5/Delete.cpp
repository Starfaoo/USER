#include "pch.h"
#include "Delete.h"
#include <fstream>
#include <sstream>
#include <vector>

bool Delete::deleteRow(int rowID, const std::string& filePath) {
    std::ifstream inFile(filePath);
    if (!inFile.is_open()) return false;

    std::string line;
    std::vector<std::string> lines;
    std::getline(inFile, line); // header
    lines.push_back(line);

    bool found = false;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string idStr;
        std::getline(ss, idStr, ',');
        int id = idStr.empty() ? -1 : std::stoi(idStr);
        if (id != rowID) {
            lines.push_back(line);
        } else {
            found = true;
        }
    }
    inFile.close();

    if (!found) return false;

    std::ofstream outFile(filePath, std::ios::trunc);
    for (const auto& l : lines) {
        outFile << l << "\n";
    }
    outFile.close();
    return true;
}