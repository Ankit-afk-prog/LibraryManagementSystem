// =============================================================================
// File: Admin.cpp
// Description: Admin class implementation
// =============================================================================

#include "../include/Admin.h"
#include "../include/Utils.h"
#include <sstream>

// Initialize static member
int Admin::idCounter = 1;

// =============================================================================
// Default Constructor
// =============================================================================
Admin::Admin() : User(), username("") {
}

// =============================================================================
// Constructor with auto-generated ID
// =============================================================================
Admin::Admin(const std::string& username, const std::string& name,
             const std::string& password)
    : User(generateNewId(), name, password), username(username) {
}

// =============================================================================
// Full Constructor (for loading from file)
// =============================================================================
Admin::Admin(const std::string& id, const std::string& username,
             const std::string& name, const std::string& password)
    : User(id, name, password), username(username) {
}

// =============================================================================
// Destructor
// =============================================================================
Admin::~Admin() {
}

// =============================================================================
// Getters and Setters
// =============================================================================
std::string Admin::getUsername() const { return username; }
void Admin::setUsername(const std::string& username) { this->username = username; }

// =============================================================================
// Display Admin Menu (Polymorphism)
// =============================================================================
void Admin::displayMenu() const {
    using namespace Utils::Color;
    
    std::cout << MAGENTA << "\n";
    Utils::printLine('=');
    Utils::printCentered("ADMIN DASHBOARD");
    Utils::printCentered("Welcome, " + name);
    Utils::printLine('=');
    std::cout << RESET;
    
    std::cout << "\n";
    std::cout << CYAN << " ─── Book Management ───\n" << RESET;
    std::cout << YELLOW << "  1." << RESET << "  Add Book\n";
    std::cout << YELLOW << "  2." << RESET << "  Remove Book\n";
    std::cout << YELLOW << "  3." << RESET << "  Update Book\n";
    std::cout << YELLOW << "  4." << RESET << "  Search Book\n";
    std::cout << YELLOW << "  5." << RESET << "  View All Books\n";
    std::cout << YELLOW << "  6." << RESET << "  View Available Books\n";
    
    std::cout << "\n" << CYAN << " ─── Student Management ───\n" << RESET;
    std::cout << YELLOW << "  7." << RESET << "  Register Student\n";
    std::cout << YELLOW << "  8." << RESET << "  Delete Student\n";
    std::cout << YELLOW << "  9." << RESET << "  View Student Details\n";
    std::cout << YELLOW << " 10." << RESET << "  View All Students\n";
    
    std::cout << "\n" << CYAN << " ─── Reports & Statistics ───\n" << RESET;
    std::cout << YELLOW << " 11." << RESET << "  View Issued Books Report\n";
    std::cout << YELLOW << " 12." << RESET << "  View Fine Report\n";
    std::cout << YELLOW << " 13." << RESET << "  View Transaction History\n";
    std::cout << YELLOW << " 14." << RESET << "  Dashboard Statistics\n";
    
    std::cout << "\n" << CYAN << " ─── System ───\n" << RESET;
    std::cout << YELLOW << " 15." << RESET << "  Save Data\n";
    std::cout << YELLOW << " 16." << RESET << "  Logout\n";
    
    std::cout << "\n";
    Utils::printLine('-');
}

// =============================================================================
// Serialize Admin Data
// =============================================================================
std::string Admin::serialize() const {
    std::stringstream ss;
    ss << id << "|" << username << "|" << name << "|" << password;
    return ss.str();
}

// =============================================================================
// Deserialize Admin Data
// =============================================================================
Admin Admin::deserialize(const std::string& data) {
    std::stringstream ss(data);
    std::string id, username, name, password;
    
    std::getline(ss, id, '|');
    std::getline(ss, username, '|');
    std::getline(ss, name, '|');
    std::getline(ss, password, '|');
    
    return Admin(id, username, name, password);
}

// =============================================================================
// Get User Type (Polymorphism)
// =============================================================================
std::string Admin::getUserType() const {
    return "ADMIN";
}

// =============================================================================
// Display Info Override
// =============================================================================
void Admin::displayInfo() const {
    using namespace Utils::Color;
    
    std::cout << MAGENTA;
    Utils::printLine('-');
    std::cout << RESET;
    
    std::cout << YELLOW << "  Admin ID:   " << RESET << id << "\n";
    std::cout << YELLOW << "  Username:   " << RESET << username << "\n";
    std::cout << YELLOW << "  Name:       " << RESET << name << "\n";
    
    std::cout << MAGENTA;
    Utils::printLine('-');
    std::cout << RESET;
}

// =============================================================================
// Static Methods
// =============================================================================
void Admin::setIdCounter(int count) { idCounter = count; }
int Admin::getIdCounter() { return idCounter; }

std::string Admin::generateNewId() {
    return Utils::generateId("AD", idCounter++);
}
