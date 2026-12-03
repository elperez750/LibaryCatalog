//
// Created by elper on 12/2/2026.
//

#ifndef LIBARYCATALOG_HELPERFUNCTIONS_H
#define LIBARYCATALOG_HELPERFUNCTIONS_H
#include <stdexcept>
#include <string>

// This function checks to make sure the string contains no digits
// Only used when processing author
bool containsNoDigits(const std::string& s);

// Reads a whole line and processes it as integer
inline int readInt(const std::string& prompt);

// Check to see if a specific char is in the string
bool lacksChar(const std::string& s, char bad);

// Makes sure string is not empty
bool hasContent(const std::string& s);

// Processes string
std::string readString(const std::string& prompt);

// encapsulates readInt, but adds bounds to what ints can be processed.
int readIntInRange(const std::string& prompt, int min, int max);

#endif // LIBARYCATALOG_HELPERFUNCTIONS_H
