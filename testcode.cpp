#include <iostream>
#include <string>
#include <unordered_map>

struct User {
    int id;
    std::string role;
    int points;
};

int main() {
    // Create the map: Key is username, Value is the User struct
    std::unordered_map<std::string, User> userDatabase;

    // 1. Inserting data
    userDatabase["DragonSlayer"] = {101, "Warrior", 550};
    userDatabase["MageQueen"] = {102, "Mage", 890};

    // 2. Accessing data
    std::string lookup = "MageQueen";
    if (userDatabase.find(lookup) != userDatabase.end()) {
        std::cout << lookup << " is a " << userDatabase[lookup].role << std::endl;
    }

    // 3. Updating data within the struct
    userDatabase["DragonSlayer"].points += 50;

    return 0;
}