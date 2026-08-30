// =============================================================================
// File: Authentication.h
// Description: Handles user authentication and session management
// =============================================================================

#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>
#include <vector>
#include <memory>
#include "User.h"
#include "Student.h"
#include "Admin.h"

// Authentication result codes
enum class AuthResult {
    SUCCESS,
    INVALID_CREDENTIALS,
    USER_NOT_FOUND,
    ALREADY_LOGGED_IN,
    SESSION_EXPIRED
};

class Authentication {
private:
    // Currently logged-in user (using polymorphism)
    User* currentUser;
    std::string currentUserType;
    bool sessionActive;
    
    // References to user collections
    std::vector<Student>* students;
    std::vector<Admin>* admins;
    
    // Session tracking
    std::string loginTime;
    int failedAttempts;
    static const int MAX_FAILED_ATTEMPTS = 3;

public:
    // Constructor
    Authentication(std::vector<Student>* students, std::vector<Admin>* admins);
    
    // Destructor
    ~Authentication();
    
    // Authentication methods
    AuthResult loginStudent(const std::string& studentId, 
                            const std::string& password);
    AuthResult loginAdmin(const std::string& username, 
                          const std::string& password);
    void logout();
    
    // Session queries
    bool isLoggedIn() const;
    bool isAdmin() const;
    bool isStudent() const;
    User* getCurrentUser() const;
    std::string getCurrentUserId() const;
    std::string getCurrentUserType() const;
    std::string getSessionDuration() const;
    
    // Password management
    bool changePassword(const std::string& oldPassword, 
                        const std::string& newPassword);
    bool verifyCurrentPassword(const std::string& password) const;
    
    // Security
    bool isLocked() const;
    void resetFailedAttempts();
    int getRemainingAttempts() const;
    
    // Display login status
    void displaySessionInfo() const;
};

#endif  // AUTHENTICATION_H
