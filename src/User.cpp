// =============================================================================
// File: User.cpp
// Description: User abstract base class implementation
// =============================================================================

#include "../include/User.h"
#include "../include/Utils.h"

// =============================================================================
// Default Constructor
// =============================================================================
User::User() : id(""), name(""), password(""), loggedIn(false) {
}

// =============================================================================
// Parameterized Constructor
// =============================================================================
User::User(const std::string& id, const std::string& name, 
           const std::string& password)
    : id(id), name(name), password(password), loggedIn(false) {
}

// =============================================================================
// Virtual Destructor
// =============================================================================
User::~User() {
    // Base class cleanup
}

// =============================================================================
// Getters
// =============================================================================
std::string User::getId() const { return id; }
std::string User::getName() const { return name; }
std::string User::getPassword() const { return password; }
bool User::isLoggedIn() const { return loggedIn; }

// =============================================================================
// Setters
// =============================================================================
void User::setName(const std::string& name) { this->name = name; }
void User::setPassword(const std::string& password) { this->password = password; }
void User::setLoggedIn(bool status) { this->loggedIn = status; }

// =============================================================================
// Password Verification
// =============================================================================
bool User::verifyPassword(const std::string& pwd) const {
    return password == pwd;
}

// =============================================================================
// Display basic user info
// =============================================================================
void User::displayInfo() const {
    std::cout << "User ID: " << id << "\n";
    std::cout << "Name: " << name << "\n";
}

// =============================================================================
// Friend function implementation
// =============================================================================
void resetUserPassword(User& user, const std::string& newPassword) {
    // Direct access to protected member via friend function
    user.password = newPassword;
    Utils::printSuccess("Password has been reset successfully.");
}
