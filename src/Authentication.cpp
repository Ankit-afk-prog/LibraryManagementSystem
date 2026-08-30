// =============================================================================
// File: Authentication.cpp
// Description: Authentication system implementation
// =============================================================================

#include "../include/Authentication.h"
#include "../include/Utils.h"
#include <algorithm>

// =============================================================================
// Constructor
// =============================================================================
Authentication::Authentication(std::vector<Student>* students, 
                               std::vector<Admin>* admins)
    : currentUser(nullptr), currentUserType(""), sessionActive(false),
      students(students), admins(admins), loginTime(""), failedAttempts(0) {
}

// =============================================================================
// Destructor
// =============================================================================
Authentication::~Authentication() {
    // Don't delete currentUser - it points to objects in vectors
    currentUser = nullptr;
}

// =============================================================================
// Student Login
// =============================================================================
AuthResult Authentication::loginStudent(const std::string& studentId,
                                         const std::string& password) {
    if (sessionActive) {
        return AuthResult::ALREADY_LOGGED_IN;
    }
    
    if (isLocked()) {
        Utils::printError("Account locked due to too many failed attempts.");
        return AuthResult::INVALID_CREDENTIALS;
    }
    
    // Find student by ID
    auto it = std::find_if(students->begin(), students->end(),
        [&studentId](const Student& s) {
            return s.getId() == studentId;
        });
    
    if (it == students->end()) {
        failedAttempts++;
        return AuthResult::USER_NOT_FOUND;
    }
    
    // Verify password
    if (!it->verifyPassword(password)) {
        failedAttempts++;
        return AuthResult::INVALID_CREDENTIALS;
    }
    
    // Successful login
    currentUser = &(*it);
    currentUserType = "STUDENT";
    sessionActive = true;
    loginTime = Utils::getCurrentDateTime();
    failedAttempts = 0;
    it->setLoggedIn(true);
    
    return AuthResult::SUCCESS;
}

// =============================================================================
// Admin Login
// =============================================================================
AuthResult Authentication::loginAdmin(const std::string& username,
                                       const std::string& password) {
    if (sessionActive) {
        return AuthResult::ALREADY_LOGGED_IN;
    }
    
    if (isLocked()) {
        Utils::printError("Account locked due to too many failed attempts.");
        return AuthResult::INVALID_CREDENTIALS;
    }
    
    // Find admin by username
    auto it = std::find_if(admins->begin(), admins->end(),
        [&username](const Admin& a) {
            return a.getUsername() == username;
        });
    
    if (it == admins->end()) {
        failedAttempts++;
        return AuthResult::USER_NOT_FOUND;
    }
    
    // Verify password
    if (!it->verifyPassword(password)) {
        failedAttempts++;
        return AuthResult::INVALID_CREDENTIALS;
    }
    
    // Successful login
    currentUser = &(*it);
    currentUserType = "ADMIN";
    sessionActive = true;
    loginTime = Utils::getCurrentDateTime();
    failedAttempts = 0;
    it->setLoggedIn(true);
    
    return AuthResult::SUCCESS;
}

// =============================================================================
// Logout
// =============================================================================
void Authentication::logout() {
    if (currentUser != nullptr) {
        currentUser->setLoggedIn(false);
    }
    
    currentUser = nullptr;
    currentUserType = "";
    sessionActive = false;
    loginTime = "";
}

// =============================================================================
// Session Queries
// =============================================================================
bool Authentication::isLoggedIn() const { return sessionActive; }
bool Authentication::isAdmin() const { return currentUserType == "ADMIN"; }
bool Authentication::isStudent() const { return currentUserType == "STUDENT"; }
User* Authentication::getCurrentUser() const { return currentUser; }

std::string Authentication::getCurrentUserId() const {
    return currentUser ? currentUser->getId() : "";
}

std::string Authentication::getCurrentUserType() const {
    return currentUserType;
}

std::string Authentication::getSessionDuration() const {
    if (!sessionActive || loginTime.empty()) {
        return "No active session";
    }
    return "Session started: " + loginTime;
}

// =============================================================================
// Password Management
// =============================================================================
bool Authentication::changePassword(const std::string& oldPassword,
                                     const std::string& newPassword) {
    if (!currentUser) {
        return false;
    }
    
    if (!currentUser->verifyPassword(oldPassword)) {
        return false;
    }
    
    // Validate new password
    if (newPassword.length() < 4) {
        Utils::printError("Password must be at least 4 characters.");
        return false;
    }
    
    currentUser->setPassword(newPassword);
    return true;
}

bool Authentication::verifyCurrentPassword(const std::string& password) const {
    return currentUser && currentUser->verifyPassword(password);
}

// =============================================================================
// Security
// =============================================================================
bool Authentication::isLocked() const {
    return failedAttempts >= MAX_FAILED_ATTEMPTS;
}

void Authentication::resetFailedAttempts() {
    failedAttempts = 0;
}

int Authentication::getRemainingAttempts() const {
    return MAX_FAILED_ATTEMPTS - failedAttempts;
}

// =============================================================================
// Display Session Info
// =============================================================================
void Authentication::displaySessionInfo() const {
    using namespace Utils::Color;
    
    if (!sessionActive) {
        Utils::printInfo("No active session.");
        return;
    }
    
    std::cout << GREEN << "\n┌─────────────────────────────────────┐\n";
    std::cout << "│         SESSION INFORMATION         │\n";
    std::cout << "├─────────────────────────────────────┤\n" << RESET;
    std::cout << "│ User Type: " << std::left << std::setw(24) 
              << currentUserType << "│\n";
    std::cout << "│ User ID:   " << std::setw(24) 
              << currentUser->getId() << "│\n";
    std::cout << "│ Name:      " << std::setw(24) 
              << currentUser->getName() << "│\n";
    std::cout << "│ Login:     " << std::setw(24) 
              << loginTime.substr(0, 19) << "│\n";
    std::cout << GREEN << "└─────────────────────────────────────┘\n" << RESET;
}
