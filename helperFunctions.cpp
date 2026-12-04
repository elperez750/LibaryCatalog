#include "helperFunctions.h"


#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


/*
 * Name: Elliott Perez
 * Student ID: 49651530
 * Honor Code: I pledge that this submission is solely my work, and that I have neither given, nor received help from anyone.
 */


// Used for processing author. Makes sure there are no numbers in the name
bool containsNoDigits(const std::string& s) {
    return s.find_first_of("0123456789") == std::string::npos;
}


// processes int as string, then attempts to read as integer and returns
int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
            throw std::runtime_error("input closed");     // Ctrl+D / EOF

        // create a stream
        std::istringstream iss(line);
        // define value and extra. Extra is simply what is left over after trying to read an int
        int value;
        char extra;
        // If we can read an int into value and we cannot read into extra (meaning nothing left)
        if (iss >> value && !(iss >> extra))
            return value;


        std::cout << "Invalid input, enter a whole number.\n";
    }
}

// Will check to make sure that we do not have a pipe character
bool lacksChar(const std::string& s, char bad) {
    return s.find(bad) == std::string::npos;
}

// Checks to see if there is at least one character
bool hasContent(const std::string& s) {
    return s.find_first_not_of(" \t\r\n") != std::string::npos;
}


bool parseString(const std::string& text) {
    return (hasContent(text) && lacksChar(text, '|'));
}

// processes string. Checks if we got an input and checks that it has something and does not include pipe character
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

// For file processing. Checks to see if the filename ends in .txt
bool hasTxtExtension(const std::string& fileName) {
    if (fileName == "") {
        return false;
    }
    if (std::filesystem::path(fileName).extension() != ".txt") {
        return false;
    }

    return true;
}


// same are readInt, except we already have integers from the file
bool parseInt(const std::string& text, int& out) {
    // Define line to read from
    std::istringstream stream(text);
    char extra;
    // try reading out to out, make sure there is nothing in extra
    return (stream >> out) && !(stream >> extra);
}


// The same as readInt, except we make sure we read an int within the expected range.

int readIntInRange(const std::string& prompt, int min, int max) {
    while (true) {
        int v = readInt(prompt);
        if (v >= min && v <= max) {
            return v;
        }
        std::cout << "Invalid input, enter a whole number between " << min << " and " << max << "\n";
    }
}


