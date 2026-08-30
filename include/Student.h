// =============================================================================
// File: Student.h
// Description: Student class - inherits from User
// =============================================================================

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <vector>
#include <string>
#include <map>

// Maximum books a student can issue
const int MAX_BOOKS_ALLOWED = 5;

// Issue record structure
struct IssueRecord {
    std::string bookId;
    std::string issueDate;
    std::string dueDate;
    
    std::string serialize() const;
    static IssueRecord deserialize(const std::string& data);
};

class Student : public User {
private:
    std::vector<IssueRecord> issuedBooks;
    double fineAmount;
    
    // Static counter for auto-generating IDs
    static int idCounter;

public:
    // Constructors
    Student();
    Student(const std::string& name, const std::string& password);
    Student(const std::string& id, const std::string& name,
            const std::string& password, double fine);
    
    // Destructor
    ~Student() override;
    
    // Getters
    const std::vector<IssueRecord>& getIssuedBooks() const;
    double getFineAmount() const;
    int getIssuedBooksCount() const;
    
    // Setters
    void setFineAmount(double amount);
    void addFine(double amount);
    void payFine(double amount);
    
    // Book operations
    bool canIssueMore() const;
    bool hasBook(const std::string& bookId) const;
    bool addIssuedBook(const std::string& bookId);
    bool removeIssuedBook(const std::string& bookId);
    IssueRecord* getIssueRecord(const std::string& bookId);
    
    // Override pure virtual functions
    void displayMenu() const override;
    std::string serialize() const override;
    std::string getUserType() const override;
    
    // Override display
    void displayInfo() const override;
    void displayIssuedBooks() const;
    
    // Deserialization
    static Student deserialize(const std::string& data);
    
    // Static methods
    static void setIdCounter(int count);
    static int getIdCounter();
    static std::string generateNewId();
    
    // Function overloading examples
    void display() const;                      // Display all info
    void display(bool showBooks) const;        // Display with option
    void display(const std::string& format) const;  // Display with format
};

#endif  // STUDENT_H
