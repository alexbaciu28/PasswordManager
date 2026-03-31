#pragma once
#include <string>

std::string sha256(const std::string& input);
std::string encrypt(const std::string& data, const std::string& key);
std::string decrypt(const std::string& data, const std::string& key);