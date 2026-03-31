#pragma once
#include <vector>
#include <string>

struct Credential {
    std::string site;
    std::string username;
    std::string password;
};

class Vault {
private:
    std::vector<Credential> credentials;

public:
    void add(const Credential& cred);
    void list() const;
    void get(const std::string& site) const;
    void remove(const std::string& site);

    std::string serialize() const;
    void deserialize(const std::string& data);
};