
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <fstream>

// Base class for Character (Player or Monster)
class Character {
protected:
    std::string name;
    int health;
    int attackPower;
    int defense;

public:
    Character(std::string name, int health, int attackPower, int defense)
        : name(name), health(health), attackPower(attackPower), defense(defense) {}

    virtual void takeDamage(int damage) {
        int damageTaken = (damage - defense > 0) ? (damage - defense) : 0;
        health -= damageTaken;
        if (health < 0) health = 0;
    }

    bool isAlive() {
        return health > 0;
    }

    virtual void attack(Character& target) {
        std::cout << name << " attacks " << target.name << " for " << attackPower << " damage!" << std::endl;
        target.takeDamage(attackPower);
    }

    void displayStats() {
        std::cout << "Name: " << name << " | Health: " << health << " | Attack: " << attackPower << " | Defense: " << defense << std::endl;
    }
};

// Derived class for Player
class Player : public Character {
private:
    int experience;
    int level;

public:
    Player(std::string name)
        : Character(name, 100, 20, 5), experience(0), level(1) {}

    void gainExperience(int exp) {
        experience += exp;
        if (experience >= 100) {
            levelUp();
        }
    }

    void levelUp() {
        level++;
        attackPower += 5;
        defense += 2;
        experience = 0;
        std::cout << name << " leveled up to level " << level << "!" << std::endl;
    }

    void attack(Character& target) override {
        std::cout << name << " attacks " << target.name << " for " << attackPower << " damage!" << std::endl;
        target.takeDamage(attackPower);
    }

    void saveData() {
        std::ofstream outFile("player_data.txt");
        outFile << name << std::endl;
        outFile << health << std::endl;
        outFile << attackPower << std::endl;
        outFile << defense << std::endl;
        outFile << experience << std::endl;
        outFile << level << std::endl;
        outFile.close();
    }

    void loadData() {
        std::ifstream inFile("player_data.txt");
        inFile >> name;
        inFile >> health;
        inFile >> attackPower;
        inFile >> defense;
        inFile >> experience;
        inFile >> level;
        inFile.close();
    }

    void showStats() {
        displayStats();
        std::cout << "Experience: " << experience << " | Level: " << level << std::endl;
    }
};

// Derived class for Monster
class Monster : public Character {
public:
    Monster(std::string name, int health, int attackPower, int defense)
        : Character(name, health, attackPower, defense) {}

    void attack(Character& target) override {
        std::cout << name << " attacks " << target.name << " for " << attackPower << " damage!" << std::endl;
        target.takeDamage(attackPower);
    }
};

// Function to simulate battle between player and monster
void battle(Player& player, Monster& monster) {
    srand(time(0));

    while (player.isAlive() && monster.isAlive()) {
        std::cout << "\nYour turn!" << std::endl;
        player.attack(monster);
        if (!monster.isAlive()) {
            std::cout << monster.name << " has been defeated!" << std::endl;
            player.gainExperience(50); // Player gains experience for winning
            break;
        }

        std::cout << "\nMonster's turn!" << std::endl;
        monster.attack(player);
        if (!player.isAlive()) {
            std::cout << player.name << " has been defeated!" << std::endl;
            break;
        }
    }
}

int main() {
    std::string playerName;
    std::cout << "Enter your character's name: ";
    std::cin >> playerName;

    Player player(playerName);

    // Check if there's saved data to load
    std::ifstream inFile("player_data.txt");
    if (inFile.good()) {
        std::cout << "Loading saved data..." << std::endl;
        player.loadData();
    }
    else {
        std::cout << "No saved data found. Starting a new game." << std::endl;
    }

    Monster monster("Goblin", 50, 10, 3);

    bool gameRunning = true;
    while (gameRunning) {
        std::cout << "\nChoose an action: \n1. Show stats \n2. Battle monster \n3. Save game \n4. Exit\n";
        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1:
            player.showStats();
            break;
        case 2:
            battle(player, monster);
            break;
        case 3:
            player.saveData();
            std::cout << "Game saved!" << std::endl;
            break;
        case 4:
            std::cout << "Exiting game..." << std::endl;
            gameRunning = false;
            break;
        default:
            std::cout << "Invalid option, try again." << std::endl;
        }
    }

    return 0;
}