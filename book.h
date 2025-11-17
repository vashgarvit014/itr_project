#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>
#include <map>

class Book {
private:
    int bookId;
    std::string title;
    std::string author;
    std::string genre;
    bool available;

public:
    Book(int bookId, const std::string& title, const std::string& author, const std::string& genre, bool available = true);
    
    // Getters
    int getBookId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getGenre() const;
    bool isAvailable() const;
    
    // Setters
    void setAvailability(bool status);
    
    // Display book details
    std::string toString() const;
    
    // Get book details as a map
    std::map<std::string, std::string> getDetails() const;
};

class BookManager {
private:
    std::vector<Book> books;
    int bookIdCounter;

public:
    BookManager();
    
    // Book operations
    int addBook(const std::string& title, const std::string& author, const std::string& genre);
    bool removeBook(int bookId);
    
    // Search operations
    Book* searchById(int bookId);
    std::vector<Book*> searchByTitle(const std::string& title);
    std::vector<Book*> searchByAuthor(const std::string& author);
    std::vector<Book*> searchByGenre(const std::string& genre);
    
    // Get all books
    std::vector<Book*> getAllBooks();
    std::vector<Book*> getAvailableBooks();
    
    // Sorting algorithms
    void sortBooksByTitle();
    void sortBooksByAuthor();
};

#endif // BOOK_H