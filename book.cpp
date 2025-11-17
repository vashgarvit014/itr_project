#include "book.h"
#include <sstream>
#include <algorithm>

// Book class implementation
Book::Book(int bookId, const std::string& title, const std::string& author, const std::string& genre, bool available)
    : bookId(bookId), title(title), author(author), genre(genre), available(available) {}

int Book::getBookId() const {
    return bookId;
}

std::string Book::getTitle() const {
    return title;
}

std::string Book::getAuthor() const {
    return author;
}

std::string Book::getGenre() const {
    return genre;
}

bool Book::isAvailable() const {
    return available;
}

void Book::setAvailability(bool status) {
    available = status;
}

std::string Book::toString() const {
    std::stringstream ss;
    ss << "ID: " << bookId << ", Title: " << title << ", Author: " << author 
       << ", Genre: " << genre << ", Status: " << (available ? "Available" : "Not Available");
    return ss.str();
}

std::map<std::string, std::string> Book::getDetails() const {
    std::map<std::string, std::string> details;
    details["book_id"] = std::to_string(bookId);
    details["title"] = title;
    details["author"] = author;
    details["genre"] = genre;
    details["available"] = available ? "true" : "false";
    return details;
}

// BookManager class implementation
BookManager::BookManager() : bookIdCounter(1000) {}

int BookManager::addBook(const std::string& title, const std::string& author, const std::string& genre) {
    int bookId = bookIdCounter++;
    books.emplace_back(bookId, title, author, genre);
    return bookId;
}

bool BookManager::removeBook(int bookId) {
    auto it = std::find_if(books.begin(), books.end(), 
                          [bookId](const Book& book) { return book.getBookId() == bookId; });
    
    if (it != books.end()) {
        books.erase(it);
        return true;
    }
    return false;
}

Book* BookManager::searchById(int bookId) {
    for (auto& book : books) {
        if (book.getBookId() == bookId) {
            return &book;
        }
    }
    return nullptr;
}

std::vector<Book*> BookManager::searchByTitle(const std::string& title) {
    // Linear search algorithm
    std::vector<Book*> results;
    std::string lowerTitle = title;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    
    for (auto& book : books) {
        std::string bookTitle = book.getTitle();
        std::transform(bookTitle.begin(), bookTitle.end(), bookTitle.begin(), ::tolower);
        
        if (bookTitle.find(lowerTitle) != std::string::npos) {
            results.push_back(&book);
        }
    }
    return results;
}

std::vector<Book*> BookManager::searchByAuthor(const std::string& author) {
    // Linear search algorithm
    std::vector<Book*> results;
    std::string lowerAuthor = author;
    std::transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(), ::tolower);
    
    for (auto& book : books) {
        std::string bookAuthor = book.getAuthor();
        std::transform(bookAuthor.begin(), bookAuthor.end(), bookAuthor.begin(), ::tolower);
        
        if (bookAuthor.find(lowerAuthor) != std::string::npos) {
            results.push_back(&book);
        }
    }
    return results;
}

std::vector<Book*> BookManager::searchByGenre(const std::string& genre) {
    // Linear search algorithm
    std::vector<Book*> results;
    std::string lowerGenre = genre;
    std::transform(lowerGenre.begin(), lowerGenre.end(), lowerGenre.begin(), ::tolower);
    
    for (auto& book : books) {
        std::string bookGenre = book.getGenre();
        std::transform(bookGenre.begin(), bookGenre.end(), bookGenre.begin(), ::tolower);
        
        if (bookGenre == lowerGenre) {
            results.push_back(&book);
        }
    }
    return results;
}

std::vector<Book*> BookManager::getAllBooks() {
    std::vector<Book*> allBooks;
    for (auto& book : books) {
        allBooks.push_back(&book);
    }
    return allBooks;
}

std::vector<Book*> BookManager::getAvailableBooks() {
    std::vector<Book*> availableBooks;
    for (auto& book : books) {
        if (book.isAvailable()) {
            availableBooks.push_back(&book);
        }
    }
    return availableBooks;
}

void BookManager::sortBooksByTitle() {
    // Bubble sort algorithm
    int n = books.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (books[j].getTitle() > books[j + 1].getTitle()) {
                std::swap(books[j], books[j + 1]);
            }
        }
    }
}

void BookManager::sortBooksByAuthor() {
    // Selection sort algorithm
    int n = books.size();
    for (int i = 0; i < n; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (books[j].getAuthor() < books[minIdx].getAuthor()) {
                minIdx = j;
            }
        }
        std::swap(books[i], books[minIdx]);
    }
}