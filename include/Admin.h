// =============================================================================
// File: Admin.h
// Description: Admin class - inherits from User
// =============================================================================

#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include <string>

class Admin : public User {
private:
    std::string username;  // Separate username for login
    
    // Static counter for auto-generating IDs
    static int idCounter;

public:
    // Constructors
    Admin();
    Admin(const std::string& username, const std::string& name, 
          const std::string& password);
    Admin(const std::string& id, const std::string& username,
          const std::string& name, const std::string& password);
    
    // Destructor
    ~Admin() override;
    
    // Getters
    std::string getUsername() const;
    
    // Setters
    void setUsername(const std::string& username);
    
    // Override pure virtual functions
    void displayMenu() const override;
    std::string serialize() const override;
    std::string getUserType() const override;
    
    // Override display
    void displayInfo() const override;
    
    // Deserialization
    static Admin deserialize(const std::string& data);
    
    // Static methods
    static void setIdCounter(int count);
    static int getIdCounter();
    static std::string generateNewId();
};

#endif  // ADMIN_H
