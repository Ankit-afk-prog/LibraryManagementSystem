// =============================================================================
// File: Book.cpp
// Description: Book class implementation
// =============================================================================

#include "../include/Book.h"
#include "../include/Utils.h"

// Initialize static member
int Book::idCounter = 1;

// =============================================================================
// Default Constructor
// =============================================================================
Book::Book() 
    : bookId(""), title(""), author(""), category(""), 
      isbn(""), totalQuantity(0), availableCopies(0) {
}

// =============================================================================
// Parameterized Constructor (auto-generates ID)
// =============================================================================
Book::Book(const std::string& title, const std::string& author,
           const std::string& category, const std::string& isbn,
           int quantity)
    : title(title), author(author), category(category),
      isbn(isbn), totalQuantity(quantity), availableCopies(quantity) {
    bookId = generateNewId();
}

// =============================================================================
// Full Constructor (with existing ID - used when loading from file)
// =============================================================================
Book::Book(const std::string& id, const std::string& title,
           const std::string& author, const std::string& category,
           const std::string& isbn, int quantity, int available)
    : bookId(id), title(title), author(author), category(category),
      isbn(isbn), totalQuantity(quantity), availableCopies(available) {
}

// =============================================================================
// Destructor
// =============================================================================
Book::~Book() {
    // No dynamic memory to clean up
}

// =============================================================================
// Getters
// =============================================================================
std::string Book::getBookId() const { return bookId; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getCategory() const { return category; }
std::string Book::getIsbn() const { return isbn; }
int Book::getTotalQuantity() const { return totalQuantity; }
int Book::getAvailableCopies() const { return availableCopies; }

// =============================================================================
// Setters
// =============================================================================
void Book::setTitle(const std::string& title) { this->title = title; }
void Book::setAuthor(const std::string& author) { this->author = author; }
void Book::setCategory(const std::string& category) { this->category = category; }
void Book::setIsbn(const std::string& isbn) { this->isbn = isbn; }
void Book::setTotalQuantity(int quantity) { this->totalQuantity = quantity; }
void Book::setAvailableCopies(int copies) { this->availableCopies = copies; }

// =============================================================================
// Issue a book (decrease available copies)
// =============================================================================
bool Book::issueBook() {
    if (availableCopies > 0) {
        availableCopies--;
        return true;
    }
    return false;
}

// =============================================================================
// Return a book (increase available copies)
// =============================================================================
bool Book::returnBook() {
    if (availableCopies < totalQuantity) {
        availableCopies++;
        return true;
    }
    return false;
}

// =============================================================================
// Check if book is available
// =============================================================================
bool Book::isAvailable() const {
    return availableCopies > 0;
}

// =============================================================================
// Display full book details
// =============================================================================
void Book::display() const {
    using namespace Utils::Color;
    
    std::cout << CYAN << "┌─────────────────────────────────────────────────┐\n";
    std::cout << "│" << BOLD << "              BOOK DETAILS                       " 
              << RESET << CYAN << "│\n";
    std::cout << "├─────────────────────────────────────────────────┤\n" << RESET;
    
    std::cout << "│ " << YELLOW << "Book ID:    " << RESET 
              << std::left << std::setw(36) << bookId << "│\n";
    std::cout << "│ " << YELLOW << "Title:      " << RESET 
              << std::left << std::setw(36) << title << "│\n";
    std::cout << "│ " << YELLOW << "Author:     " << RESET 
              << std::left << std::setw(36) << author << "│\n";
    std::cout << "│ " << YELLOW << "Category:   " << RESET 
              << std::left << std::setw(36) << category << "│\n";
    std::cout << "│ " << YELLOW << "ISBN:       " << RESET 
              << std::left << std::setw(36) << isbn << "│\n";
    std::cout << "│ " << YELLOW << "Total Qty:  " << RESET 
              << std::left << std::setw(36) << totalQuantity << "│\n";
    
    // Color-coded availability
    std::string availStr = std::to_string(availableCopies);
    if (availableCopies > 0) {
        std::cout << "│ " << YELLOW << "Available:  " << GREEN 
                  << std::left << std::setw(36) << availStr << RESET << "│\n";
    } else {
        std::cout << "│ " << YELLOW << "Available:  " << RED 
                  << std::left << std::setw(36) << "0 (Out of Stock)" << RESET << "│\n";
    }
    
    std::cout << CYAN << "└─────────────────────────────────────────────────┘\n" << RESET;
}

// =============================================================================
// Display brief book info (for lists)
// =============================================================================
void Book::displayBrief() const {
    using namespace Utils::Color;
    
    std::cout << "│ " << std::left << std::setw(8) << bookId
              << "│ " << std::setw(25) << (title.length() > 24 ? title.substr(0, 22) + ".." : title)
              << "│ " << std::setw(18) << (author.length() > 17 ? author.substr(0, 15) + ".." : author)
              << "│ " << std::setw(5) << totalQuantity
              << "│ ";
    
    if (availableCopies > 0) {
        std::cout << GREEN << std::setw(5) << availableCopies << RESET;
    } else {
        std::cout << RED << std::setw(5) << "0" << RESET;
    }
    std::cout << "│\n";
}

// =============================================================================
// Serialize book to string for file storage
// =============================================================================
std::string Book::serialize() const {
    std::stringstream ss;
    ss << bookId << "|" << title << "|" << author << "|" 
       << category << "|" << isbn << "|" << totalQuantity << "|" << availableCopies;
    return ss.str();
}

// =============================================================================
// Deserialize book from string
// =============================================================================
Book Book::deserialize(const std::string& data) {
    std::stringstream ss(data);
    std::string id, title, author, category, isbn;
    int total, available;
    
    std::getline(ss, id, '|');
    std::getline(ss, title, '|');
    std::getline(ss, author, '|');
    std::getline(ss, category, '|');
    std::getline(ss, isbn, '|');
    ss >> total;
    ss.ignore();
    ss >> available;
    
    return Book(id, title, author, category, isbn, total, available);
}

// =============================================================================
// Static methods for ID management
// =============================================================================
void Book::setIdCounter(int count) { idCounter = count; }
int Book::getIdCounter() { return idCounter; }

std::string Book::generateNewId() {
    return Utils::generateId("BK", idCounter++);
}

// =============================================================================
// Operator overloading
// =============================================================================
bool Book::operator==(const Book& other) const {
    return bookId == other.bookId;
}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    os << "Book[" << book.bookId << "]: " << book.title 
       << " by " << book.author;
    return os;
}
