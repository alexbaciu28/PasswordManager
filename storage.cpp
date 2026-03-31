#include "storage.h"
#include <fstream>

void saveToFile(const std::string& filename, const std::string& data) {
    std::ofstream file(filename, std::ios::binary);
    file << data;
}

std::string loadFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) return "";

    return std::string((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
}

bool fileExists(const std::string& filename) {
    std::ifstream f(filename);
    return f.good();
}