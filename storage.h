#pragma once
#include <string>

void saveToFile(const std::string& filename, const std::string& data);
std::string loadFromFile(const std::string& filename);
bool fileExists(const std::string& filename);