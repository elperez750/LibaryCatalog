//
// Created by elper on 12/2/2026.
//

#ifndef LIBARYCATALOG_HELPERFUNCTIONS_H
#define LIBARYCATALOG_HELPERFUNCTIONS_H
#include <stdexcept>
#include <string>
/*
 * Name: Elliott Perez
 * Student ID: 49651530
 * Honor Code: I pledge that this submission is solely my work, and that I have neither given, nor received help from anyone.
 */

bool containsNoDigits(const std::string& s);
inline int readInt(const std::string& prompt);
bool hasTxtExtension(const std::string& name);
bool lacksChar(const std::string& s, char bad);
bool parseInt(const std::string& prompt, int& out);
bool parseString(const std::string& text);
bool hasContent(const std::string& s);
std::string readString(const std::string& prompt);
int readIntInRange(const std::string& prompt, int min, int max);


#endif // LIBARYCATALOG_HELPERFUNCTIONS_H
