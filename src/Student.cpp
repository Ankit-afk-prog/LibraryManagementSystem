// =============================================================================
// File: Student.cpp
// Description: Student class implementation
// =============================================================================

#include "../include/Student.h"
#include "../include/Utils.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Initialize static member
int Student::idCounter = 1;

// =============================================================================
// IssueRecord Methods
// =============================================================================
std::string IssueRecord::serialize() const {
    return bookId + ":" + issueDate + ":" + dueDate;
}

IssueRecord IssueRecord::deserialize(const std::string& data) {
    IssueRecord record;
    std::stringstream ss(data);
    std::getline(ss, record.bookId, ':');
    std::getline(ss, record.issueDate, ':');
    std::getline(ss, record.dueDate, ':');
    return record;
}

// =============================================================================
// Default Constructor
// =============================================================================
Student::Student() : User(), fineAmount(0.0) {
}

// =============================================================================
// Constructor with auto-generated ID
// =============================================================================
Student::Student(const std::string& name, const std::string& password)
    : User(generateNewId(), name, password), fineAmount(0.0) {
}

// =============================================================================
// Full Constructor (for loading from file)
// =============================================================================
Student::Student(const std::string& id, const std::string& name,
                 const std::string& password, double fine)
    : User(id, name, password), fineAmount(fine) {
}

// =============================================================================
// Destructor
// =============================================================================
Student::~Student() {
    issuedBooks.clear();
}

// =============================================================================
// Getters
// =============================================================================
const std::vector<IssueRecord>& Student::getIssuedBooks() const {
    return issuedBooks;
}

double Student::getFineAmount() const { return fineAmount; }

int Student::getIssuedBooksCount() const {
    return static_cast<int>(issuedBooks.size());
}

// =============================================================================
// Fine Management
// =============================================================================
void Student::setFineAmount(double amount) { fineAmount = amount; }
void Student::addFine(double amount) { fineAmount += amount; }

void Student::payFine(double amount) {
    fineAmount = std::max(0.0, fineAmount - amount);
}

// =============================================================================
// Book Operations
// =============================================================================
bool Student::canIssueMore() const {
    return static_cast<int>(issuedBooks.size()) < MAX_BOOKS_ALLOWED;
}

bool Student::hasBook(const std::string& bookId) const {
    for (const auto& record : issuedBooks) {
        if (record.bookId == bookId) {
            return true;
        }
    }
    return false;
}

bool Student::addIssuedBook(const std::string& bookId) {
    if (!canIssueMore() || hasBook(bookId)) {
        return false;
    }
    
    IssueRecord record;
    record.bookId = bookId;
    record.issueDate = Utils::getCurrentDate();
    
    // Due date is 15 days from issue date
    auto now = std::chrono::system_clock::now();
    auto due = now + std::chrono::hours(24 * 15);
    auto dueTime = std::chrono::system_clock::to_time_t(due);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&dueTime), "%Y-%m-%d");
    record.dueDate = ss.str();
    
    issuedBooks.push_back(record);
    return true;
}

bool Student::removeIssuedBook(const std::string& bookId) {
    auto it = std::find_if(issuedBooks.begin(), issuedBooks.end(),
        [&bookId](const IssueRecord& record) {
            return record.bookId == bookId;
        });
    
    if (it != issuedBooks.end()) {
        issuedBooks.erase(it);
        return true;
    }
    return false;
}

IssueRecord* Student::getIssueRecord(const std::string& bookId) {
    for (auto& record : issuedBooks) {
        if (record.bookId == bookId) {
            return &record;
        }
    }
    return nullptr;
}

// =============================================================================
// Display Student Menu (Polymorphism)
// =============================================================================
void Student::displayMenu() const {
    using namespace Utils::Color;
    
    std::cout << CYAN << "\n";
    Utils::printLine('=');
    Utils::printCentered("STUDENT DASHBOARD");
    Utils::printCentered("Welcome, " + name);
    Utils::printLine('=');
    std::cout << RESET;
    
    std::cout << "\n";
    std::cout << YELLOW << "  1." << RESET << " Search Book\n";
    std::cout << YELLOW << "  2." << RESET << " Issue Book\n";
    std::cout << YELLOW << "  3." << RESET << " Return Book\n";
    std::cout << YELLOW << "  4." << RESET << " View My Books\n";
    std::cout << YELLOW << "  5." << RESET << " View Fine\n";
    std::cout << YELLOW << "  6." << RESET << " Change Password\n";
    std::cout << YELLOW << "  7." << RESET << " Logout\n";
    std::cout << "\n";
    Utils::printLine('-');
}

// =============================================================================
// Serialize Student Data
// =============================================================================
std::string Student::serialize() const {
    std::stringstream ss;
    ss << id << "|" << name << "|" << password << "|" 
       << std::fixed << std::setprecision(2) << fineAmount << "|";
    
    // Serialize issued books
    ss << issuedBooks.size();
    for (const auto& record : issuedBooks) {
        ss << "|" << record.serialize();
    }
    
    return ss.str();
}

// =============================================================================
// Deserialize Student Data
// =============================================================================
Student Student::deserialize(const std::string& data) {
    std::stringstream ss(data);
    std::string id, name, password;
    double fine;
    size_t bookCount;
    
    std::getline(ss, id, '|');
    std::getline(ss, name, '|');
    std::getline(ss, password, '|');
    ss >> fine;
    ss.ignore();
    ss >> bookCount;
    ss.ignore();
    
    Student student(id, name, password, fine);
    
    // Deserialize issued books
    for (size_t i = 0; i < bookCount; ++i) {
        std::string recordData;
        std::getline(ss, recordData, '|');
        if (!recordData.empty()) {
            student.issuedBooks.push_back(IssueRecord::deserialize(recordData));
        }
    }
    
    return student;
}

// =============================================================================
// Get User Type (Polymorphism)
// =============================================================================
std::string Student::getUserType() const {
    return "STUDENT";
}

// =============================================================================
// Display Info Override
// =============================================================================
void Student::displayInfo() const {
    using namespace Utils::Color;
    
    std::cout << CYAN;
    Utils::printLine('-');
    std::cout << RESET;
    
    std::cout << YELLOW << "  Student ID:    " << RESET << id << "\n";
    std::cout << YELLOW << "  Name:          " << RESET << name << "\n";
    std::cout << YELLOW << "  Books Issued:  " << RESET 
              << issuedBooks.size() << "/" << MAX_BOOKS_ALLOWED << "\n";
    
    if (fineAmount > 0) {
        std::cout << YELLOW << "  Fine Amount:   " << RED << "₹" 
                  << std::fixed << std::setprecision(2) << fineAmount 
                  << RESET << "\n";
    } else {
        std::cout << YELLOW << "  Fine Amount:   " << GREEN << "₹0.00 (No dues)" 
                  << RESET << "\n";
    }
    
    std::cout << CYAN;
    Utils::printLine('-');
    std::cout << RESET;
}

// =============================================================================
// Display Issued Books
// =============================================================================
void Student::displayIssuedBooks() const {
    using namespace Utils::Color;
    
    if (issuedBooks.empty()) {
        Utils::printInfo("No books currently issued.");
        return;
    }
    
    std::cout << "\n" << CYAN;
    std::cout << "┌──────────┬─────────────┬─────────────┐\n";
    std::cout << "│ " << BOLD << "Book ID  " << RESET << CYAN 
              << "│ " << BOLD << "Issue Date  " << RESET << CYAN
              << "│ " << BOLD << "Due Date    " << RESET << CYAN << "│\n";
    std::cout << "├──────────┼─────────────┼─────────────┤\n" << RESET;
    
    std::string today = Utils::getCurrentDate();
    
    for (const auto& record : issuedBooks) {
        std::cout << "│ " << std::left << std::setw(8) << record.bookId << " │ "
                  << std::setw(11) << record.issueDate << " │ ";
        
        // Highlight overdue books
        if (today > record.dueDate) {
            std::cout << RED << std::setw(11) << record.dueDate << RESET << " │\n";
        } else {
            std::cout << GREEN << std::setw(11) << record.dueDate << RESET << " │\n";
        }
    }
    
    std::cout << CYAN << "└──────────┴─────────────┴─────────────┘\n" << RESET;
}

// =============================================================================
// Static Methods
// =============================================================================
void Student::setIdCounter(int count) { idCounter = count; }
int Student::getIdCounter() { return idCounter; }

std::string Student::generateNewId() {
    return Utils::generateId("ST", idCounter++);
}

// =============================================================================
// Function Overloading Examples
// =============================================================================
void Student::display() const {
    displayInfo();
    displayIssuedBooks();
}

void Student::display(bool showBooks) const {
    displayInfo();
    if (showBooks) {
        displayIssuedBooks();
    }
}

void Student::display(const std::string& format) const {
    if (format == "brief") {
        std::cout << "[" << id << "] " << name 
                  << " (Books: " << issuedBooks.size() 
                  << ", Fine: ₹" << fineAmount << ")\n";
    } else if (format == "detailed") {
        display();
    } else {
        displayInfo();
    }
}
