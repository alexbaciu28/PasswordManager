#include "vault.h"
#include <algorithm>
#include <iostream>
#include <sstream>

void Vault::add(const Credential& cred) {
    credentials.push_back(cred);
}

void Vault::list() const {
    for (const auto& c : credentials)
        std::cout << "- " << c.site << "\n";
}

void Vault::get(const std::string& site) const {
    for (const auto& c : credentials) {
        if (c.site == site) {
            std::cout << "Username: " << c.username << "\n";
            std::cout << "Password: " << c.password << "\n";
            return;
        }
    }
    std::cout << "Not found\n";
}

void Vault::remove(const std::string& site) {
    credentials.erase(
        remove_if(credentials.begin(), credentials.end(),
            [&](const Credential& c) { return c.site == site; }),
        credentials.end()
    );
}

std::string Vault::serialize() const {
    std::stringstream ss;
    for (const auto& c : credentials) {
        ss << c.site << "|" << c.username << "|" << c.password << "\n";
    }
    return ss.str();
}

void Vault::deserialize(const std::string& data) {
    credentials.clear();
    std::stringstream ss(data);
    std::string line;

    while (std::getline(ss, line)) {
        std::stringstream ls(line);
        std::string site, user, pass;

        std::getline(ls, site, '|');
        std::getline(ls, user, '|');
        std::getline(ls, pass, '|');

        credentials.push_back({site, user, pass});
    }
}