// =============================================================================
// File: Library.cpp
// Description: Library class implementation - main business logic
// =============================================================================

#include "../include/Library.h"
#include "../include/Utils.h"
#include <iomanip>
#include <numeric>

// =============================================================================
// Constructor
// =============================================================================
Library::Library() 
    : totalBooksIssued(0), totalBooksReturned(0), totalFinesCollected(0.0) {
    initializeSystem();
}

// =============================================================================
// Destructor
// =============================================================================
Library::~Library() {
    saveAllData();
}

// =============================================================================
// Initialize System
// =============================================================================
void Library::initializeSystem() {
    try {
        loadAllData();
        
        // Create authentication system
        auth = std::make_unique<Authentication>(&students, &admins);
        
        Utils::showLoading("Initializing Library System", 800);
        
    } catch (const FileException& e) {
        Utils::printWarning("Data file issue: " + std::string(e.what()));
        Utils::printInfo("Starting with empty library.");
        
        // Initialize default admin
        admins.push_back(Admin("AD0001", "admin", "Administrator", "admin123"));
        Admin::setIdCounter(2);
        
        auth = std::make_unique<Authentication>(&students, &admins);
    }
}

// =============================================================================
// Load All Data
// =============================================================================
void Library::loadAllData() {
    books = FileManager::loadBooks();
    students = FileManager::loadStudents();
    admins = FileManager::loadAdmins();
    transactions = FileManager::loadTransactions();
    
    rebuildIndices();
}

// =============================================================================
// Save All Data
// =============================================================================
void Library::saveAllData() {
    try {
        FileManager::saveBooks(books);
        FileManager::saveStudents(students);
        FileManager::saveAdmins(admins);
        Utils::printSuccess("All data saved successfully.");
    } catch (const FileException& e) {
        Utils::printError("Error saving data: " + std::string(e.what()));
    }
}

// =============================================================================
// Rebuild Lookup Indices
// =============================================================================
void Library::rebuildIndices() {
    bookIdIndex.clear();
    studentIdIndex.clear();
    isbnIndex.clear();
    
    for (size_t i = 0; i < books.size(); ++i) {
        bookIdIndex[books[i].getBookId()] = i;
        isbnIndex[books[i].getIsbn()] = i;
    }
    
    for (size_t i = 0; i < students.size(); ++i) {
        studentIdIndex[students[i].getId()] = i;
    }
}

// =============================================================================
// Book Operations
// =============================================================================
bool Library::addBook(const std::string& title, const std::string& author,
                      const std::string& category, const std::string& isbn,
                      int quantity) {
    // Check for duplicate ISBN
    if (isbnIndex.find(isbn) != isbnIndex.end()) {
        Utils::printError("A book with this ISBN already exists.");
        return false;
    }
    
    Book newBook(title, author, category, isbn, quantity);
    
    bookIdIndex[newBook.getBookId()] = books.size();
    isbnIndex[isbn] = books.size();
    books.push_back(newBook);
    
    Utils::printSuccess("Book added successfully. ID: " + newBook.getBookId());
    return true;
}

bool Library::removeBook(const std::string& bookId) {
    auto it = bookIdIndex.find(bookId);
    if (it == bookIdIndex.end()) {
        Utils::printError("Book not found.");
        return false;
    }
    
    // Check if any copies are issued
    Book& book = books[it->second];
    if (book.getAvailableCopies() < book.getTotalQuantity()) {
        Utils::printError("Cannot remove: some copies are currently issued.");
        return false;
    }
    
    // Remove from collections
    isbnIndex.erase(book.getIsbn());
    books.erase(books.begin() + it->second);
    
    // Rebuild indices
    rebuildIndices();
    
    Utils::printSuccess("Book removed successfully.");
    return true;
}

bool Library::updateBook(const std::string& bookId) {
    Book* book = findBookById(bookId);
    if (!book) {
        Utils::printError("Book not found.");
        return false;
    }
    
    using namespace Utils;
    
    std::cout << "\nCurrent book details:\n";
    book->display();
    
    std::cout << "\nEnter new details (press Enter to keep current value):\n";
    
    std::string input;
    
    std::cout << "Title [" << book->getTitle() << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) book->setTitle(input);
    
    std::cout << "Author [" << book->getAuthor() << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) book->setAuthor(input);
    
    std::cout << "Category [" << book->getCategory() << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) book->setCategory(input);
    
    std::cout << "Total Quantity [" << book->getTotalQuantity() << "]: ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        int newQty = std::stoi(input);
        int diff = newQty - book->getTotalQuantity();
        book->setTotalQuantity(newQty);
        book->setAvailableCopies(book->getAvailableCopies() + diff);
    }
    
    printSuccess("Book updated successfully.");
    return true;
}

Book* Library::findBookById(const std::string& bookId) {
    auto it = bookIdIndex.find(bookId);
    if (it != bookIdIndex.end()) {
        return &books[it->second];
    }
    return nullptr;
}

Book* Library::findBookByIsbn(const std::string& isbn) {
    auto it = isbnIndex.find(isbn);
    if (it != isbnIndex.end()) {
        return &books[it->second];
    }
    return nullptr;
}

// =============================================================================
// Book Search Methods (Function Overloading)
// =============================================================================
std::vector<Book*> Library::searchBooks(const std::string& query) {
    std::vector<Book*> results;
    std::string lowerQuery = Utils::toLower(query);
    
    for (auto& book : books) {
        if (Utils::containsIgnoreCase(book.getTitle(), query) ||
            Utils::containsIgnoreCase(book.getAuthor(), query) ||
            Utils::containsIgnoreCase(book.getCategory(), query) ||
            Utils::containsIgnoreCase(book.getIsbn(), query) ||
            Utils::containsIgnoreCase(book.getBookId(), query)) {
            results.push_back(&book);
        }
    }
    
    return results;
}

std::vector<Book*> Library::searchBooksByTitle(const std::string& title) {
    std::vector<Book*> results;
    for (auto& book : books) {
        if (Utils::containsIgnoreCase(book.getTitle(), title)) {
            results.push_back(&book);
        }
    }
    return results;
}

std::vector<Book*> Library::searchBooksByAuthor(const std::string& author) {
    std::vector<Book*> results;
    for (auto& book : books) {
        if (Utils::containsIgnoreCase(book.getAuthor(), author)) {
            results.push_back(&book);
        }
    }
    return results;
}

std::vector<Book*> Library::searchBooksByCategory(const std::string& category) {
    std::vector<Book*> results;
    for (auto& book : books) {
        if (Utils::containsIgnoreCase(book.getCategory(), category)) {
            results.push_back(&book);
        }
    }
    return results;
}

// =============================================================================
// Book Display Methods
// =============================================================================
void Library::displayAllBooks() const {
    using namespace Utils::Color;
    
    if (books.empty()) {
        Utils::printInfo("No books in the library.");
        return;
    }
    
    std::cout << "\n" << CYAN << BOLD;
    std::cout << "┌──────────┬───────────────────────────┬────────────────────┬───────┬───────┐\n";
    std::cout << "│ Book ID  │ Title                     │ Author             │ Total │ Avail │\n";
    std::cout << "├──────────┼───────────────────────────┼────────────────────┼───────┼───────┤\n";
    std::cout << RESET;
    
    for (const auto& book : books) {
        book.displayBrief();
    }
    
    std::cout << CYAN;
    std::cout << "└──────────┴───────────────────────────┴────────────────────┴───────┴───────┘\n";
    std::cout << RESET;
    
    std::cout << "\nTotal: " << books.size() << " book(s)\n";
}

void Library::displayAvailableBooks() const {
    using namespace Utils::Color;
    
    std::vector<const Book*> available;
    for (const auto& book : books) {
        if (book.isAvailable()) {
            available.push_back(&book);
        }
    }
    
    if (available.empty()) {
        Utils::printInfo("No books currently available.");
        return;
    }
    
    std::cout << "\n" << CYAN << BOLD;
    std::cout << "┌──────────┬───────────────────────────┬────────────────────┬───────┬───────┐\n";
    std::cout << "│ Book ID  │ Title                     │ Author             │ Total │ Avail │\n";
    std::cout << "├──────────┼───────────────────────────┼────────────────────┼───────┼───────┤\n";
    std::cout << RESET;
    
    for (const auto* book : available) {
        book->displayBrief();
    }
    
    std::cout << CYAN;
    std::cout << "└──────────┴───────────────────────────┴────────────────────┴───────┴───────┘\n";
    std::cout << RESET;
    
    std::cout << "\nAvailable: " << available.size() << " book(s)\n";
}

void Library::displayBookDetails(const std::string& bookId) const {
    auto it = bookIdIndex.find(bookId);
    if (it != bookIdIndex.end()) {
        books[it->second].display();
    } else {
        Utils::printError("Book not found.");
    }
}

// =============================================================================
// Student Operations
// =============================================================================
bool Library::registerStudent(const std::string& name, const std::string& password) {
    if (name.empty() || password.empty()) {
        Utils::printError("Name and password cannot be empty.");
        return false;
    }
    
    if (password.length() < 4) {
        Utils::printError("Password must be at least 4 characters.");
        return false;
    }
    
    Student newStudent(name, password);
    
    studentIdIndex[newStudent.getId()] = students.size();
    students.push_back(newStudent);
    
    Utils::printSuccess("Student registered. ID: " + newStudent.getId());
    return true;
}

bool Library::deleteStudent(const std::string& studentId) {
    auto it = studentIdIndex.find(studentId);
    if (it == studentIdIndex.end()) {
        Utils::printError("Student not found.");
        return false;
    }
    
    Student& student = students[it->second];
    
    // Check if student has issued books
    if (!student.getIssuedBooks().empty()) {
        Utils::printError("Cannot delete: student has issued books.");
        return false;
    }
    
    // Check for pending fines
    if (student.getFineAmount() > 0) {
        Utils::printError("Cannot delete: student has pending fines.");
        return false;
    }
    
    students.erase(students.begin() + it->second);
    rebuildIndices();
    
    Utils::printSuccess("Student deleted successfully.");
    return true;
}

Student* Library::findStudentById(const std::string& studentId) {
    auto it = studentIdIndex.find(studentId);
    if (it != studentIdIndex.end()) {
        return &students[it->second];
    }
    return nullptr;
}

void Library::displayAllStudents() const {
    using namespace Utils::Color;
    
    if (students.empty()) {
        Utils::printInfo("No students registered.");
        return;
    }
    
    std::cout << "\n" << CYAN << BOLD;
    std::cout << "┌──────────┬───────────────────────────┬───────┬────────────┐\n";
    std::cout << "│ ID       │ Name                      │ Books │ Fine (₹)   │\n";
    std::cout << "├──────────┼───────────────────────────┼───────┼────────────┤\n";
    std::cout << RESET;
    
    for (const auto& student : students) {
        std::cout << "│ " << std::left << std::setw(8) << student.getId()
                  << " │ " << std::setw(25) 
                  << (student.getName().length() > 24 ? 
                      student.getName().substr(0, 22) + ".." : student.getName())
                  << " │ " << std::setw(5) << student.getIssuedBooksCount()
                  << " │ ";
        
        if (student.getFineAmount() > 0) {
            std::cout << RED << std::setw(10) << std::fixed << std::setprecision(2) 
                      << student.getFineAmount() << RESET;
        } else {
            std::cout << GREEN << std::setw(10) << "0.00" << RESET;
        }
        std::cout << " │\n";
    }
    
    std::cout << CYAN;
    std::cout << "└──────────┴───────────────────────────┴───────┴────────────┘\n";
    std::cout << RESET;
    
    std::cout << "\nTotal: " << students.size() << " student(s)\n";
}

void Library::displayStudentDetails(const std::string& studentId) const {
    auto it = studentIdIndex.find(studentId);
    if (it != studentIdIndex.end()) {
        students[it->second].display();
    } else {
        Utils::printError("Student not found.");
    }
}

// =============================================================================
// Issue/Return Operations
// =============================================================================
bool Library::issueBook(const std::string& studentId, const std::string& bookId) {
    Student* student = findStudentById(studentId);
    if (!student) {
        Utils::printError("Student not found.");
        return false;
    }
    
    Book* book = findBookById(bookId);
    if (!book) {
        Utils::printError("Book not found.");
        return false;
    }
    
    // Validation checks
    if (!student->canIssueMore()) {
        Utils::printError("Maximum book limit reached (" + 
                          std::to_string(MAX_BOOKS_ALLOWED) + " books).");
        return false;
    }
    
    if (student->hasBook(bookId)) {
        Utils::printError("You already have this book.");
        return false;
    }
    
    if (!book->isAvailable()) {
        Utils::printError("Book is not available.");
        return false;
    }
    
    if (student->getFineAmount() > 0) {
        Utils::printWarning("You have pending fines. Please clear them first.");
        Utils::printInfo("Fine amount: ₹" + std::to_string(student->getFineAmount()));
        return false;
    }
    
    // Process issue
    book->issueBook();
    student->addIssuedBook(bookId);
    
    // Record transaction
    Transaction trans;
    trans.transactionId = FileManager::generateTransactionId();
    trans.studentId = studentId;
    trans.bookId = bookId;
    trans.type = "ISSUE";
    trans.date = Utils::getCurrentDateTime();
    trans.fineAmount = 0.0;
    
    transactions.push_back(trans);
    FileManager::saveTransaction(trans);
    
    totalBooksIssued++;
    
    Utils::printSuccess("Book issued successfully!");
    Utils::printInfo("Due date: " + student->getIssueRecord(bookId)->dueDate);
    
    return true;
}

bool Library::returnBook(const std::string& studentId, const std::string& bookId) {
    Student* student = findStudentById(studentId);
    if (!student) {
        Utils::printError("Student not found.");
        return false;
    }
    
    if (!student->hasBook(bookId)) {
        Utils::printError("This book was not issued to you.");
        return false;
    }
    
    Book* book = findBookById(bookId);
    if (!book) {
        Utils::printError("Book record not found.");
        return false;
    }
    
    // Calculate fine
    IssueRecord* record = student->getIssueRecord(bookId);
    double fine = calculateFine(record->issueDate);
    
    if (fine > 0) {
        student->addFine(fine);
        Utils::printWarning("Late return! Fine added: ₹" + 
                            std::to_string(static_cast<int>(fine)));
    }
    
    // Process return
    book->returnBook();
    student->removeIssuedBook(bookId);
    
    // Record transaction
    Transaction trans;
    trans.transactionId = FileManager::generateTransactionId();
    trans.studentId = studentId;
    trans.bookId = bookId;
    trans.type = "RETURN";
    trans.date = Utils::getCurrentDateTime();
    trans.fineAmount = fine;
    
    transactions.push_back(trans);
    FileManager::saveTransaction(trans);
    
    totalBooksReturned++;
    totalFinesCollected += fine;
    
    Utils::printSuccess("Book returned successfully!");
    
    return true;
}

double Library::calculateFine(const std::string& issueDate) const {
    std::string today = Utils::getCurrentDate();
    int days = Utils::daysBetween(issueDate, today);
    
    // 15 days allowed, ₹5 per day after that
    const int ALLOWED_DAYS = 15;
    const double FINE_PER_DAY = 5.0;
    
    if (days > ALLOWED_DAYS) {
        return (days - ALLOWED_DAYS) * FINE_PER_DAY;
    }
    
    return 0.0;
}

// =============================================================================
// Report Methods
// =============================================================================
void Library::displayIssuedBooksReport() const {
    using namespace Utils::Color;
    
    Utils::printHeader("ISSUED BOOKS REPORT");
    
    bool found = false;
    
    for (const auto& student : students) {
        if (!student.getIssuedBooks().empty()) {
            found = true;
            std::cout << "\n" << YELLOW << "Student: " << RESET 
                      << student.getName() << " (" << student.getId() << ")\n";
            student.displayIssuedBooks();
        }
    }
    
    if (!found) {
        Utils::printInfo("No books are currently issued.");
    }
}

void Library::displayFineReport() const {
    using namespace Utils::Color;
    
    Utils::printHeader("FINE REPORT");
    
    std::cout << "\n" << CYAN << BOLD;
    std::cout << "┌──────────┬───────────────────────────┬────────────┐\n";
    std::cout << "│ ID       │ Student Name              │ Fine (₹)   │\n";
    std::cout << "├──────────┼───────────────────────────┼────────────┤\n";
    std::cout << RESET;
    
    double totalFines = 0.0;
    int studentsWithFines = 0;
    
    for (const auto& student : students) {
        if (student.getFineAmount() > 0) {
            studentsWithFines++;
            totalFines += student.getFineAmount();
            
            std::cout << "│ " << std::left << std::setw(8) << student.getId()
                      << " │ " << std::setw(25) 
                      << (student.getName().length() > 24 ? 
                          student.getName().substr(0, 22) + ".." : student.getName())
                      << " │ " << RED << std::right << std::setw(10) 
                      << std::fixed << std::setprecision(2) 
                      << student.getFineAmount() << RESET << " │\n";
        }
    }
    
    std::cout << CYAN;
    std::cout << "└──────────┴───────────────────────────┴────────────┘\n";
    std::cout << RESET;
    
    std::cout << "\nStudents with fines: " << studentsWithFines << "\n";
    std::cout << YELLOW << "Total outstanding fines: ₹" << RESET
              << std::fixed << std::setprecision(2) << totalFines << "\n";
}

void Library::displayTransactionHistory() const {
    using namespace Utils::Color;
    
    Utils::printHeader("TRANSACTION HISTORY");
    
    if (transactions.empty()) {
        Utils::printInfo("No transactions recorded.");
        return;
    }
    
    std::cout << "\n" << CYAN << BOLD;
    std::cout << "┌───────────┬──────────┬──────────┬────────┬─────────────────────┬──────────┐\n";
    std::cout << "│ Trans ID  │ Student  │ Book     │ Type   │ Date                │ Fine (₹) │\n";
    std::cout << "├───────────┼──────────┼──────────┼────────┼─────────────────────┼──────────┤\n";
    std::cout << RESET;
    
    // Show last 20 transactions (most recent first)
    int count = 0;
    for (auto it = transactions.rbegin(); 
         it != transactions.rend
