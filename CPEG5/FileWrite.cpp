// FileWrite.cpp
#include "pch.h"
#include "FileWrite.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

// Small helper to avoid any Windows max macro conflicts.
static inline int max_int(int a, int b) { return (a < b) ? b : a; }

// trim whitespace
static inline std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

// remove surrounding quotes and unescape double-quotes inside
static inline std::string unquote(const std::string& s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        std::string inner = s.substr(1, s.size() - 2);
        std::string out;
        out.reserve(inner.size());
        for (size_t i = 0; i < inner.size(); ++i) {
            if (inner[i] == '"' && i + 1 < inner.size() && inner[i + 1] == '"') {
                out.push_back('"');
                ++i;
            }
            else out.push_back(inner[i]);
        }
        return out;
    }
    return s;
}

// Escape CSV field: if contains comma or quote, wrap in quotes and double quotes inside
static inline std::string escapeCSV(const std::string& s) {
    bool needQuotes = false;
    for (char c : s) {
        if (c == ',' || c == '"' || c == '\n' || c == '\r') { needQuotes = true; break; }
    }
    if (!needQuotes) return s;
    std::string out;
    out.push_back('"');
    for (char c : s) {
        if (c == '"') { out.push_back('"'); out.push_back('"'); }
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

// Split a CSV line into fields, handling quoted fields containing commas.
// Keeps quotes in tokens (unquote later).
static inline std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> parts;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            // keep quotes in token so we can unquote deterministically later
            inQuotes = !inQuotes;
            cur.push_back(c);
        }
        else if (c == ',' && !inQuotes) {
            parts.push_back(cur);
            cur.clear();
        }
        else {
            cur.push_back(c);
        }
    }
    // push last
    parts.push_back(cur);
    return parts;
}

// ---------------- Implementations ----------------

bool FileWrite::addQuestion(const std::string& path, const std::string& question, const std::string& answer) {
    if (question.empty() || answer.empty()) return false;

    // find last numeric ID in file
    int lastId = 0;
    {
        std::ifstream in(path, std::ios::binary);
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                auto parts = splitCSVLine(line);
                if (!parts.empty()) {
                    std::string idStr = trim(unquote(parts[0]));
                    try {
                        int id = std::stoi(idStr);
                        lastId = max_int(lastId, id);
                    }
                    catch (...) { /* ignore */ }
                }
            }
        }
    }

    int newId = lastId + 1;
    std::ofstream out(path, std::ios::app | std::ios::binary);
    if (!out.is_open()) return false;

    out << newId << "," << escapeCSV(question) << "," << escapeCSV(answer) << "\n";
    out.close();
    return true;
}

bool FileWrite::addMultiple(const std::string& path,
    const std::vector<std::string>& questions,
    const std::vector<std::string>& answers) {
    if (questions.size() != answers.size() || questions.empty()) return false;

    // find last ID
    int lastId = 0;
    {
        std::ifstream in(path, std::ios::binary);
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                auto parts = splitCSVLine(line);
                if (!parts.empty()) {
                    std::string idStr = trim(unquote(parts[0]));
                    try {
                        int id = std::stoi(idStr);
                        lastId = max_int(lastId, id);
                    }
                    catch (...) {}
                }
            }
        }
    }

    std::ofstream out(path, std::ios::app | std::ios::binary);
    if (!out.is_open()) return false;

    for (size_t i = 0; i < questions.size(); ++i) {
        ++lastId;
        out << lastId << "," << escapeCSV(questions[i]) << "," << escapeCSV(answers[i]) << "\n";
    }
    out.close();
    return true;
}

bool FileWrite::readLastRow(const std::string& path, int& outId, std::string& outQuestion, std::string& outAnswer) {
    outId = -1;
    outQuestion.clear();
    outAnswer.clear();

    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;

    std::string line;
    std::string lastLine;
    while (std::getline(in, line)) {
        if (!line.empty()) lastLine = line;
    }
    in.close();

    if (lastLine.empty()) return false;
    auto parts = splitCSVLine(lastLine);
    if (parts.size() < 3) return false;

    try { outId = std::stoi(trim(unquote(parts[0]))); }
    catch (...) { outId = -1; }
    outQuestion = unquote(trim(parts[1]));
    outAnswer = unquote(trim(parts[2]));
    return true;
}
