#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include "book.h"
#include "user.h"

class Transaction {
private:
    int transactionId;
    int userId;
    int bookId;
    std::string transactionType; // "borrow" or "return"
    std::time_t timestamp;
    std::time_t dueDate;

public:
    Transaction(int transactionId, int userId, int bookId, 
                const std::string& transactionType, std::time_t timestamp = 0);
    
    // Getters
    int getTransactionId() const;
    int getUserId() const;
    int getBookId() const;
    std::string getTransactionType() const;
    std::time_t getTimestamp() const;
    std::time_t getDueDate() const;
    
    // Check if book is overdue
    bool isOverdue() const;
    
    // Get days remaining until due date
    int getDaysRemaining() const;
    
    // Display transaction details
    std::string toString() const;
};

class TransactionManager {
private:
    std::vector<Transaction> transactions;
    int transactionIdCounter;
    BookManager* bookManager;
    UserManager* userManager;

public:
    TransactionManager(BookManager* bookManager, UserManager* userManager);
    
    // Transaction operations
    std::map<std::string, std::string> borrowBook(int userId, int bookId);
    std::map<std::string, std::string> returnBook(int userId, int bookId);
    
    // Get transaction by user and book
    Transaction* getBorrowTransaction(int userId, int bookId);
    
    // Get transactions
    std::vector<Transaction*> getUserTransactions(int userId);
    std::vector<Transaction*> getBookTransactions(int bookId);
    std::vector<Transaction*> getAllTransactions();
    
    // Get overdue books
    std::vector<std::map<std::string, void*>> getOverdueBooks();
};

#endif // TRANSACTION_H