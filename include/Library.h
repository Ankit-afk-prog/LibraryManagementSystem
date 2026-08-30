// =============================================================================
// File: Library.h
// Description: Main Library class managing all operations
// =============================================================================

#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <memory>
#include <algorithm>

#include "Book.h"
#include "Student.h"
#include "Admin.h"
#include "Authentication.h"
#include "FileManager.h"

class Library {
private:
    // Collections using STL containers
    std::vector<Book> books;
    std::vector<Student> students;
    std::vector<Admin> admins;
    std::vector<Transaction> transactions;
    
    // Fast lookup maps
    std::unordered_map<std::string, size_t> bookIdIndex;
    std::unordered_map<std::string, size_t> studentIdIndex;
    std::unordered_map<std::string, size_t> isbnIndex;
    
    // Authentication system
    std::unique_ptr<Authentication> auth;
    
    // Statistics
    int totalBooksIssued;
    int totalBooksReturned;
    double totalFinesCollected;
    
    // Private helper methods
    void rebuildIndices();
    void loadAllData();
    void initializeSystem();

public:
    // Constructor and Destructor
    Library();
    ~Library();
    
    // Delete copy operations (singleton-like behavior)
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;
    
    // ======================== Book Operations ========================
    bool addBook(const std::string& title, const std::string& author,
                 const std::string& category, const std::string& isbn,
                 int quantity);
    bool removeBook(const std::string& bookId);
    bool updateBook(const std::string& bookId);
    Book* findBookById(const std::string& bookId);
    Book* findBookByIsbn(const std::string& isbn);
    
    // Book search methods (function overloading)
    std::vector<Book*> searchBooks(const std::string& query);
    std::vector<Book*> searchBooksByTitle(const std::string& title);
    std::vector<Book*> searchBooksByAuthor(const std::string& author);
    std::vector<Book*> searchBooksByCategory(const std::string& category);
    
    // Book display methods
    void displayAllBooks() const;
    void displayAvailableBooks() const;
    void displayBookDetails(const std::string& bookId) const;
    
    // ======================== Student Operations ========================
    bool registerStudent(const std::string& name, const std::string& password);
    bool deleteStudent(const std::string& studentId);
    Student* findStudentById(const std::string& studentId);
    
    // Student display methods
    void displayAllStudents() const;
    void displayStudentDetails(const std::string& studentId) const;
    
    // ======================== Issue/Return Operations ========================
    bool issueBook(const std::string& studentId, const std::string& bookId);
    bool returnBook(const std::string& studentId, const std::string& bookId);
    double calculateFine(const std::string& issueDate) const;
    
    // ======================== Report Methods ========================
    void displayIssuedBooksReport() const;
    void displayFineReport() const;
    void displayTransactionHistory() const;
    void displayDashboardStats() const;
    void displayTopBorrowedBooks(int count = 5) const;
    void displayMostActiveStudents(int count = 5) const;
    
    // ======================== Authentication ========================
    AuthResult loginStudent(const std::string& id, const std::string& password);
    AuthResult loginAdmin(const std::string& username, const std::string& password);
    void logout();
    bool isLoggedIn() const;
    bool isAdminLoggedIn() const;
    bool isStudentLoggedIn() const;
    User* getCurrentUser() const;
    std::string getCurrentUserId() const;
    
    // Password change
    bool changeCurrentUserPassword(const std::string& oldPwd, 
                                   const std::string& newPwd);
    
    // ======================== Data Persistence ========================
    void saveAllData();
    void loadData();
    void backupData();
    
    // ======================== Menu Display ========================
    void displayMainMenu() const;
    void displayCurrentUserMenu() const;
    
    // ======================== Search UI ========================
    void displaySearchMenu() const;
    void performSearch();
    
    // ======================== Getters for Statistics ========================
    size_t getTotalBooks() const;
    size_t getTotalStudents() const;
    size_t getTotalAvailableBooks() const;
    size_t getTotalIssuedBooks() const;
};

#endif  // LIBRARY_H
