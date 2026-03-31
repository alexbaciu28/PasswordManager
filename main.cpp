#include <iostream>
#include <fstream>
#include "vault.h"
#include "crypto.h"
#include "storage.h"

int main() {
    Vault vault;

    std::string masterPassword;
    std::cout << "Enter master password: ";
    std::cin >> masterPassword;

    std::string key = sha256(masterPassword);

    if (!fileExists("../data/master.hash")) {
        std::cout << "Setting up new vault...\n";

        std::string hash = sha256(masterPassword);
        saveToFile("../data/master.hash", hash);

        std::cout << "Master password set.\n";
    } else {
        std::string storedHash = loadFromFile("../data/master.hash");
        std::string inputHash = sha256(masterPassword);

        if (storedHash != inputHash) {
            std::cout << "Wrong password! Exiting...\n";
            return 1;
        }
    }

    std::string encrypted = loadFromFile("../data/vault.dat");
    if (!encrypted.empty()) {
        std::string decrypted = decrypt(encrypted, key);
        vault.deserialize(decrypted);
    }

    std::string command;

    while (true) {
        std::cout << "\n> ";
        std::cin >> command;

        if (command == "add") {
            Credential c;
            std::cout << "Site: ";
            std::cin >> c.site;
            std::cout << "Username: ";
            std::cin >> c.username;
            std::cout << "Password: ";
            std::cin >> c.password;

            vault.add(c);
        }

        else if (command == "list") {
            vault.list();
        }

        else if (command == "get") {
            std::string site;
            std::cin >> site;
            vault.get(site);
        }

        else if (command == "delete") {
            std::string site;
            std::cin >> site;
            vault.remove(site);
        }

        else if (command == "help") {
            std::cout << "add [Add new credentials]\n\n";
            std::cout << "list [List all stored credentials]\n\n";
            std::cout << "get <site> [Show credentials for <site>]\n\n";
            std::cout << "delete <site> [Delete credentials for <site>]\n\n";
            std::cout << "exit [Exit Password Manager]";
        }

        else if (command == "exit") {
            std::string data = vault.serialize();
            std::string encrypted = encrypt(data, key);
            saveToFile("../data/vault.dat", encrypted);

            break;
        }
    }

    return 0;
}
