// =============================================================================
// File: FileManager.h
// Description: Handles all file I/O operations for persistent storage
// =============================================================================

#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include "Book.h"
#include "Student.h"
#include "Admin.h"

// Transaction record for history
struct Transaction {
    std::string transactionId;
    std::string studentId;
    std::string bookId;
    std::string type;  // "ISSUE" or "RETURN"
    std::string date;
    double fineAmount;
    
    std::string serialize() const;
    static Transaction deserialize(const std::string& data);
};

class FileManager {
private:
    // File paths
    static const std::string DATA_DIR;
    static const std::string BOOKS_FILE;
    static const std::string STUDENTS_FILE;
    static const std::string ADMINS_FILE;
    static const std::string TRANSACTIONS_FILE;
    
    // Transaction ID counter
    static int transactionCounter;
    
    // Private helper methods
    static void ensureDirectoryExists();
    static bool fileExists(const std::string& filename);

public:
    // Book file operations
    static void saveBooks(const std::vector<Book>& books);
    static std::vector<Book> loadBooks();
    
    // Student file operations
    static void saveStudents(const std::vector<Student>& students);
    static std::vector<Student> loadStudents();
    
    // Admin file operations
    static void saveAdmins(const std::vector<Admin>& admins);
    static std::vector<Admin> loadAdmins();
    
    // Transaction operations
    static void saveTransaction(const Transaction& trans);
    static std::vector<Transaction> loadTransactions();
    static void clearTransactions();
    
    // Utility methods
    static std::string generateTransactionId();
    static void initializeDefaultAdmin();
    static void backupData();
    
    // Counter management
    static void saveCounters(int bookCount, int studentCount, 
                             int adminCount, int transCount);
    static void loadCounters(int& bookCount, int& studentCount,
                             int& adminCount, int& transCount);
};

// Custom exception for file operations
class FileException : public std::runtime_error {
public:
    explicit FileException(const std::string& message)
        : std::runtime_error(message) {}
};

#endif  // FILE_MANAGER_H
