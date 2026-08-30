// =============================================================================
// File: FileManager.cpp
// Description: FileManager implementation for data persistence
// =============================================================================

#include "../include/FileManager.h"
#include "../include/Utils.h"
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

// =============================================================================
// Static member initialization
// =============================================================================
const std::string FileManager::DATA_DIR = "data/";
const std::string FileManager::BOOKS_FILE = "data/books.txt";
const std::string FileManager::STUDENTS_FILE = "data/students.txt";
const std::string FileManager::ADMINS_FILE = "data/admins.txt";
const std::string FileManager::TRANSACTIONS_FILE = "data/transactions.txt";
int FileManager::transactionCounter = 1;

// =============================================================================
// Transaction Serialization
// =============================================================================
std::string Transaction::serialize() const {
    std::stringstream ss;
    ss << transactionId << "|" << studentId << "|" << bookId << "|"
       << type << "|" << date << "|" << std::fixed << std::setprecision(2) 
       << fineAmount;
    return ss.str();
}

Transaction Transaction::deserialize(const std::string& data) {
    Transaction trans;
    std::stringstream ss(data);
    
    std::getline(ss, trans.transactionId, '|');
    std::getline(ss, trans.studentId, '|');
    std::getline(ss, trans.bookId, '|');
    std::getline(ss, trans.type, '|');
    std::getline(ss, trans.date, '|');
    ss >> trans.fineAmount;
    
    return trans;
}

// =============================================================================
// Helper Methods
// =============================================================================
void FileManager::ensureDirectoryExists() {
    try {
        if (!fs::exists(DATA_DIR)) {
            fs::create_directory(DATA_DIR);
        }
    } catch (const fs::filesystem_error& e) {
        throw FileException("Cannot create data directory: " + 
                            std::string(e.what()));
    }
}

bool FileManager::fileExists(const std::string& filename) {
    return fs::exists(filename);
}

// =============================================================================
// Book File Operations
// =============================================================================
void FileManager::saveBooks(const std::vector<Book>& books) {
    ensureDirectoryExists();
    
    std::ofstream file(BOOKS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open books file for writing.");
    }
    
    // Write header with count
    file << books.size() << "\n";
    
    for (const auto& book : books) {
        file << book.serialize() << "\n";
    }
    
    file.close();
}

std::vector<Book> FileManager::loadBooks() {
    std::vector<Book> books;
    
    if (!fileExists(BOOKS_FILE)) {
        return books;  // Return empty vector if file doesn't exist
    }
    
    std::ifstream file(BOOKS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open books file for reading.");
    }
    
    try {
        size_t count;
        file >> count;
        file.ignore();
        
        std::string line;
        int maxId = 0;
        
        while (std::getline(file, line)) {
            if (!line.empty()) {
                Book book = Book::deserialize(line);
                books.push_back(book);
                
                // Track highest ID for counter
                std::string idNum = book.getBookId().substr(2);
                int num = std::stoi(idNum);
                maxId = std::max(maxId, num);
            }
        }
        
        Book::setIdCounter(maxId + 1);
        
    } catch (const std::exception& e) {
        throw FileException("Error parsing books file: " + std::string(e.what()));
    }
    
    file.close();
    return books;
}

// =============================================================================
// Student File Operations
// =============================================================================
void FileManager::saveStudents(const std::vector<Student>& students) {
    ensureDirectoryExists();
    
    std::ofstream file(STUDENTS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open students file for writing.");
    }
    
    file << students.size() << "\n";
    
    for (const auto& student : students) {
        file << student.serialize() << "\n";
    }
    
    file.close();
}

std::vector<Student> FileManager::loadStudents() {
    std::vector<Student> students;
    
    if (!fileExists(STUDENTS_FILE)) {
        return students;
    }
    
    std::ifstream file(STUDENTS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open students file for reading.");
    }
    
    try {
        size_t count;
        file >> count;
        file.ignore();
        
        std::string line;
        int maxId = 0;
        
        while (std::getline(file, line)) {
            if (!line.empty()) {
                Student student = Student::deserialize(line);
                students.push_back(student);
                
                std::string idNum = student.getId().substr(2);
                int num = std::stoi(idNum);
                maxId = std::max(maxId, num);
            }
        }
        
        Student::setIdCounter(maxId + 1);
        
    } catch (const std::exception& e) {
        throw FileException("Error parsing students file: " + 
                            std::string(e.what()));
    }
    
    file.close();
    return students;
}

// =============================================================================
// Admin File Operations
// =============================================================================
void FileManager::saveAdmins(const std::vector<Admin>& admins) {
    ensureDirectoryExists();
    
    std::ofstream file(ADMINS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open admins file for writing.");
    }
    
    file << admins.size() << "\n";
    
    for (const auto& admin : admins) {
        file << admin.serialize() << "\n";
    }
    
    file.close();
}

std::vector<Admin> FileManager::loadAdmins() {
    std::vector<Admin> admins;
    
    if (!fileExists(ADMINS_FILE)) {
        // Create default admin if file doesn't exist
        initializeDefaultAdmin();
        admins.push_back(Admin("AD0001", "admin", "Administrator", "admin123"));
        Admin::setIdCounter(2);
        return admins;
    }
    
    std::ifstream file(ADMINS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open admins file for reading.");
    }
    
    try {
        size_t count;
        file >> count;
        file.ignore();
        
        std::string line;
        int maxId = 0;
        
        while (std::getline(file, line)) {
            if (!line.empty()) {
                Admin admin = Admin::deserialize(line);
                admins.push_back(admin);
                
                std::string idNum = admin.getId().substr(2);
                int num = std::stoi(idNum);
                maxId = std::max(maxId, num);
            }
        }
        
        Admin::setIdCounter(maxId + 1);
        
    } catch (const std::exception& e) {
        throw FileException("Error parsing admins file: " + std::string(e.what()));
    }
    
    file.close();
    return admins;
}

// =============================================================================
// Transaction Operations
// =============================================================================
void FileManager::saveTransaction(const Transaction& trans) {
    ensureDirectoryExists();
    
    std::ofstream file(TRANSACTIONS_FILE, std::ios::app);
    if (!file.is_open()) {
        throw FileException("Cannot open transactions file for writing.");
    }
    
    file << trans.serialize() << "\n";
    file.close();
}

std::vector<Transaction> FileManager::loadTransactions() {
    std::vector<Transaction> transactions;
    
    if (!fileExists(TRANSACTIONS_FILE)) {
        return transactions;
    }
    
    std::ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) {
        throw FileException("Cannot open transactions file for reading.");
    }
    
    std::string line;
    int maxId = 0;
    
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Transaction trans = Transaction::deserialize(line);
            transactions.push_back(trans);
            
            // Track highest transaction ID
            if (trans.transactionId.substr(0, 2) == "TR") {
                std::string idNum = trans.transactionId.substr(2);
                int num = std::stoi(idNum);
                maxId = std::max(maxId, num);
            }
        }
    }
    
    transactionCounter = maxId + 1;
    file.close();
    return transactions;
}

void FileManager::clearTransactions() {
    std::ofstream file(TRANSACTIONS_FILE, std::ios::trunc);
    file.close();
}

// =============================================================================
// Utility Methods
// =============================================================================
std::string FileManager::generateTransactionId() {
    return Utils::generateId("TR", transactionCounter++);
}

void FileManager::initializeDefaultAdmin() {
    ensureDirectoryExists();
    
    std::ofstream file(ADMINS_FILE);
    if (file.is_open()) {
        file << "1\n";
        file << "AD0001|admin|Administrator|admin123\n";
        file.close();
    }
}

void FileManager::backupData() {
    ensureDirectoryExists();
    
    std::string timestamp = Utils::getCurrentDate();
    std::string backupDir = DATA_DIR + "backup_" + timestamp + "/";
    
    try {
        fs::create_directory(backupDir);
        
        if (fileExists(BOOKS_FILE)) {
            fs::copy(BOOKS_FILE, backupDir + "books.txt");
        }
        if (fileExists(STUDENTS_FILE)) {
            fs::copy(STUDENTS_FILE, backupDir + "students.txt");
        }
        if (fileExists(ADMINS_FILE)) {
            fs::copy(ADMINS_FILE, backupDir + "admins.txt");
        }
        if (fileExists(TRANSACTIONS_FILE)) {
            fs::copy(TRANSACTIONS_FILE, backupDir + "transactions.txt");
        }
        
        Utils::printSuccess("Backup created: " + backupDir);
        
    } catch (const fs::filesystem_error& e) {
        throw FileException("Backup failed: " + std::string(e.what()));
    }
}

void FileManager::saveCounters(int bookCount, int studentCount,
                                int adminCount, int transCount) {
    ensureDirectoryExists();
    
    std::ofstream file(DATA_DIR + "counters.txt");
    if (file.is_open()) {
        file << bookCount << "\n" << studentCount << "\n"
             << adminCount << "\n" << transCount << "\n";
        file.close();
    }
}

void FileManager::loadCounters(int& bookCount, int& studentCount,
                                int& adminCount, int& transCount) {
    std::string counterFile = DATA_DIR + "counters.txt";
    
    if (!fileExists(counterFile)) {
        bookCount = studentCount = adminCount = transCount = 1;
        return;
    }
    
    std::ifstream file(counterFile);
    if (file.is_open()) {
        file >> bookCount >> studentCount >> adminCount >> transCount;
        file.close();
    }
}
