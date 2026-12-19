// InputUtils.h
// Module 1 (Menu, validation, persistence) - Owner: Mahad Munir
// Safe console input: every read goes through std::getline and is parsed
// by hand, so letters instead of numbers, empty lines or out-of-range
// values are rejected with a message instead of breaking std::cin.
#ifndef INPUTUTILS_H
#define INPUTUTILS_H

#include <string>

// Thrown when standard input is closed (Ctrl+Z / end of a piped file),
// so the program can save and exit cleanly instead of looping forever.
struct InputClosed {};

namespace io {
    std::string trim(const std::string& s);
    std::string toUpper(const std::string& s);

    // Whole string must be an optional sign followed by 1..9 digits.
    bool parseInt(const std::string& text, int& out);

    // Splits line on delim into parts[0..maxParts-1]; returns the count.
    int splitLine(const std::string& line, char delim, std::string* parts, int maxParts);

    int readInt(const std::string& prompt, int minValue, int maxValue);
    std::string readLine(const std::string& prompt);       // non-empty, no '|'
    std::string readCode(const std::string& prompt);       // upper-case, no spaces
    char readSectionLetter(const std::string& prompt);     // A, B or C
    void pause();
}

#endif
