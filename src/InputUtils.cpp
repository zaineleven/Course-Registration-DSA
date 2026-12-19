// InputUtils.cpp
// Module 1 (Menu, validation, persistence) - Owner: Mahad Munir
#include <iostream>
#include "InputUtils.h"

using std::cin;
using std::cout;
using std::string;

namespace io {

string trim(const string& s) {
    unsigned int start = 0, end = s.size();
    // Skip a UTF-8 byte-order mark (files saved by Notepad, piped input).
    if (end >= 3 && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF) start = 3;
    while (start < end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) start++;
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) end--;
    return s.substr(start, end - start);
}

string toUpper(const string& s) {
    string out = s;
    for (unsigned int i = 0; i < out.size(); i++)
        if (out[i] >= 'a' && out[i] <= 'z') out[i] = (char)(out[i] - 'a' + 'A');
    return out;
}

bool parseInt(const string& text, int& out) {
    string t = trim(text);
    if (t.empty()) return false;
    unsigned int i = 0;
    bool negative = false;
    if (t[0] == '-' || t[0] == '+') {
        negative = (t[0] == '-');
        i = 1;
    }
    if (i == t.size() || t.size() - i > 9) return false;   // 9 digits cannot overflow int
    int value = 0;
    for (; i < t.size(); i++) {
        if (t[i] < '0' || t[i] > '9') return false;
        value = value * 10 + (t[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

int splitLine(const string& line, char delim, string* parts, int maxParts) {
    int n = 0;
    string current;
    for (unsigned int i = 0; i < line.size(); i++) {
        if (line[i] == delim) {
            if (n < maxParts) parts[n] = trim(current);
            n++;
            current.clear();
        } else {
            current += line[i];
        }
    }
    if (n < maxParts) parts[n] = trim(current);
    n++;
    return n;
}

static string readRaw(const string& prompt) {
    cout << prompt;
    string line;
    if (!std::getline(cin, line)) throw InputClosed();
    return trim(line);
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string line = readRaw(prompt);
        int value;
        if (!parseInt(line, value)) {
            cout << "  Please enter a whole number.\n";
        } else if (value < minValue || value > maxValue) {
            cout << "  Please enter a number from " << minValue << " to " << maxValue << ".\n";
        } else {
            return value;
        }
    }
}

string readLine(const string& prompt) {
    while (true) {
        string line = readRaw(prompt);
        if (line.empty()) cout << "  Input cannot be empty.\n";
        else if (line.find('|') != string::npos) cout << "  The '|' character is not allowed.\n";
        else return line;
    }
}

string readCode(const string& prompt) {
    while (true) {
        string code = toUpper(readLine(prompt));
        bool ok = code.size() <= 10;
        for (unsigned int i = 0; i < code.size() && ok; i++)
            if (!((code[i] >= 'A' && code[i] <= 'Z') || (code[i] >= '0' && code[i] <= '9') || code[i] == '-')) ok = false;
        if (ok) return code;
        cout << "  Codes use letters, digits or '-' only (max 10 characters), e.g. CS201.\n";
    }
}

char readSectionLetter(const string& prompt) {
    while (true) {
        string s = toUpper(readLine(prompt));
        if (s.size() == 1 && s[0] >= 'A' && s[0] <= 'C') return s[0];
        cout << "  Section must be A, B or C.\n";
    }
}

void pause() {
    cout << "\nPress Enter to continue...";
    string line;
    if (!std::getline(cin, line)) throw InputClosed();
}

}  // namespace io
