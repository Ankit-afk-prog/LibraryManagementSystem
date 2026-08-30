// =============================================================================
// File: Book.h
// Description: Book class declaration with all book-related attributes
// =============================================================================

#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>

class Book {
private:
    std::string bookId;
    std::string title;
    std::string author;
    std::string category;
    std::string isbn;
    int totalQuantity;
    int availableCopies;

    // Static counter for auto-generating IDs
    static int idCounter;

public:
    // Constructors
    Book();
    Book(const std::string& title, const std::string& author,
         const std::string& category, const std::string& isbn,
         int quantity);
    Book(const std::string& id, const std::string& title, 
         const std::string& author, const std::string& category,
         const std::string& isbn, int quantity, int available);

    // Destructor
    ~Book();

    // Getters
    std::string getBookId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getCategory() const;
    std::string getIsbn() const;
    int getTotalQuantity() const;
    int getAvailableCopies() const;

    // Setters
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setCategory(const std::string& category);
    void setIsbn(const std::string& isbn);
    void setTotalQuantity(int quantity);
    void setAvailableCopies(int copies);

    // Book operations
    bool issueBook();      // Decrease available copies
    bool returnBook();     // Increase available copies
    bool isAvailable() const;

    // Display methods
    void display() const;
    void displayBrief() const;

    // Serialization for file handling
    std::string serialize() const;
    static Book deserialize(const std::string& data);

    // Static methods
    static void setIdCounter(int count);
    static int getIdCounter();
    static std::string generateNewId();

    // Operator overloading
    bool operator==(const Book& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Book& book);
};

#endif  // BOOK_H
