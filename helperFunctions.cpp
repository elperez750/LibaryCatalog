#include <iostream>
#include <sstream>
#include <string>

bool containsNoDigits(const std::string& s) {
    return s.find_first_of("0123456789") == std::string::npos;
}


int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
            throw std::runtime_error("input closed");     // Ctrl+D / EOF

        std::istringstream iss(line);
        int value;
        char extra;
        if (iss >> value && !(iss >> extra))              // number parsed, nothing left over
            return value;

        std::cout << "Invalid input, enter a whole number.\n";
    }
}

// Will check to make sure that we do not have a pipe character
static bool lacksChar(const std::string& s, char bad) {
    return s.find(bad) == std::string::npos;
}

// Checks to see if there is at least one character
static bool hasContent(const std::string& s) {
    return s.find_first_not_of(" \t\r\n") != std::string::npos;
}

// processes string. Checks if we got an input andd checks that it has something and does not include pipe character
std::string readString(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;


        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("input closed");
        }


        // If we at least have one char and are lacking the pipe character
        if (hasContent(line) && lacksChar(line, '|')) {
            return line;
        }

    }
}

// will be used to make sure our choice is between 0 and 8
int readIntInRange(const std::string& prompt, int min, int max) {
    while (true) {
        int v = readInt(prompt);
        if (v >= min && v <= max) {
            return v;
        }
        std::cout << "Invalid input, enter a whole number between " << min << " and " << max << "\n";
    }
}