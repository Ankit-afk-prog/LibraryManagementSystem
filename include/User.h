// =============================================================================
// File: User.h
// Description: Abstract base class for all users (Admin, Student)
// =============================================================================

#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

// Abstract base class implementing abstraction
class User {
protected:
    std::string id;
    std::string name;
    std::string password;
    bool loggedIn;

public:
    // Constructor
    User();
    User(const std::string& id, const std::string& name, 
         const std::string& password);
    
    // Virtual destructor (important for polymorphism)
    virtual ~User();
    
    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getPassword() const;
    bool isLoggedIn() const;
    
    // Setters
    void setName(const std::string& name);
    void setPassword(const std::string& password);
    void setLoggedIn(bool status);
    
    // Password verification
    bool verifyPassword(const std::string& pwd) const;
    
    // Pure virtual functions (abstraction)
    virtual void displayMenu() const = 0;
    virtual std::string serialize() const = 0;
    virtual std::string getUserType() const = 0;
    
    // Virtual display method
    virtual void displayInfo() const;
    
    // Friend function for password reset assistance
    friend void resetUserPassword(User& user, const std::string& newPassword);
};

// Friend function declaration
void resetUserPassword(User& user, const std::string& newPassword);

#endif  // USER_H
