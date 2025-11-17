#include "transaction.h"
#include <sstream>
#include <iomanip>
#include <ctime>

// Transaction class implementation
Transaction::Transaction(int transactionId, int userId, int bookId, 
                        const std::string& transactionType, std::time_t timestamp)
    : transactionId(transactionId), userId(userId), bookId(bookId), transactionType(transactionType) {
    
    this->timestamp = timestamp ? timestamp : std::time(nullptr);
    
    // Set due date for borrow transactions (14 days from now)
    if (transactionType == "borrow") {
        dueDate = this->timestamp + (14 * 24 * 60 * 60); // 14 days in seconds
    } else {
        dueDate = 0;
    }
}

int Transaction::getTransactionId() const {
    return transactionId;
}

int Transaction::getUserId() const {
    return userId;
}

int Transaction::getBookId() const {
    return bookId;
}

std::string Transaction::getTransactionType() const {
    return transactionType;
}

std::time_t Transaction::getTimestamp() const {
    return timestamp;
}

std::time_t Transaction::getDueDate() const {
    return dueDate;
}

bool Transaction::isOverdue() const {
    if (transactionType == "borrow" && dueDate > 0) {
        return std::time(nullptr) > dueDate;
    }
    return false;
}

int Transaction::getDaysRemaining() const {
    if (transactionType == "borrow" && dueDate > 0) {
        std::time_t now = std::time(nullptr);
        if (dueDate > now) {
            return static_cast<int>((dueDate - now) / (24 * 60 * 60));
        }
    }
    return 0;
}

std::string Transaction::toString() const {
    std::stringstream ss;
    ss << "ID: " << transactionId << ", User: " << userId << ", Book: " << bookId 
       << ", Type: " << transactionType;
    
    // Format timestamp
    char timeBuffer[26];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(timeBuffer, 26, "%Y-%m-%d %H:%M", timeinfo);
    ss << ", Date: " << timeBuffer;
    
    // Format due date for borrow transactions
    if (transactionType == "borrow" && dueDate > 0) {
        char dueBuffer[26];
        struct tm* dueinfo = localtime(&dueDate);
        strftime(dueBuffer, 26, "%Y-%m-%d", dueinfo);
        ss << ", Due: " << dueBuffer;
    }
    
    return ss.str();
}

// TransactionManager class implementation
TransactionManager::TransactionManager(BookManager* bookManager, UserManager* userManager)
    : transactionIdCounter(10000), bookManager(bookManager), userManager(userManager) {}

std::map<std::string, std::string> TransactionManager::borrowBook(int userId, int bookId) {
    std::map<std::string, std::string> result;
    
    // Check if user exists
    User* user = userManager->getUserById(userId);
    if (!user) {
        result["success"] = "false";
        result["message"] = "User not found";
        return result;
    }
    
    // Check if book exists and is available
    Book* book = bookManager->searchById(bookId);
    if (!book) {
        result["success"] = "false";
        result["message"] = "Book not found";
        return result;
    }
    
    if (!book->isAvailable()) {
        result["success"] = "false";
        result["message"] = "Book is not available for borrowing";
        return result;
    }
    
    // Create transaction
    int transactionId = transactionIdCounter++;
    Transaction transaction(transactionId, userId, bookId, "borrow");
    transactions.push_back(transaction);
    
    // Update book availability
    book->setAvailability(false);
    
    // Update user's borrowed books
    user->borrowBook(bookId);
    
    result["success"] = "true";
    result["message"] = "Book borrowed successfully";
    result["transaction_id"] = std::to_string(transactionId);
    
    // Format due date
    char dueBuffer[26];
    std::time_t dueDate = transaction.getDueDate();
    struct tm* dueinfo = localtime(&dueDate);
    strftime(dueBuffer, 26, "%Y-%m-%d", dueinfo);
    result["due_date"] = dueBuffer;
    
    return result;
}

std::map<std::string, std::string> TransactionManager::returnBook(int userId, int bookId) {
    std::map<std::string, std::string> result;
    
    // Check if user exists
    User* user = userManager->getUserById(userId);
    if (!user) {
        result["success"] = "false";
        result["message"] = "User not found";
        return result;
    }
    
    // Check if book exists
    Book* book = bookManager->searchById(bookId);
    if (!book) {
        result["success"] = "false";
        result["message"] = "Book not found";
        return result;
    }
    
    // Check if user has borrowed this book
    std::vector<int> borrowedBooks = user->getBorrowedBooks();
    if (std::find(borrowedBooks.begin(), borrowedBooks.end(), bookId) == borrowedBooks.end()) {
        result["success"] = "false";
        result["message"] = "This book was not borrowed by this user";
        return result;
    }
    
    // Create return transaction
    int transactionId = transactionIdCounter++;
    Transaction transaction(transactionId, userId, bookId, "return");
    transactions.push_back(transaction);
    
    // Update book availability
    book->setAvailability(true);
    
    // Update user's borrowed books
    user->returnBook(bookId);
    
    // Check if book is returned late
    Transaction* borrowTransaction = getBorrowTransaction(userId, bookId);
    bool isLate = borrowTransaction && borrowTransaction->isOverdue();
    
    result["success"] = "true";
    result["message"] = "Book returned successfully";
    result["transaction_id"] = std::to_string(transactionId);
    result["late_return"] = isLate ? "true" : "false";
    
    return result;
}

Transaction* TransactionManager::getBorrowTransaction(int userId, int bookId) {
    // Find the most recent borrow transaction for this user and book
    for (auto it = transactions.rbegin(); it != transactions.rend(); ++it) {
        if (it->getUserId() == userId && 
            it->getBookId() == bookId && 
            it->getTransactionType() == "borrow") {
            return &(*it);
        }
    }
    return nullptr;
}

std::vector<Transaction*> TransactionManager::getUserTransactions(int userId) {
    std::vector<Transaction*> userTransactions;
    for (auto& transaction : transactions) {
        if (transaction.getUserId() == userId) {
            userTransactions.push_back(&transaction);
        }
    }
    return userTransactions;
}

std::vector<Transaction*> TransactionManager::getBookTransactions(int bookId) {
    std::vector<Transaction*> bookTransactions;
    for (auto& transaction : transactions) {
        if (transaction.getBookId() == bookId) {
            bookTransactions.push_back(&transaction);
        }
    }
    return bookTransactions;
}

std::vector<Transaction*> TransactionManager::getAllTransactions() {
    std::vector<Transaction*> allTransactions;
    for (auto& transaction : transactions) {
        allTransactions.push_back(&transaction);
    }
    return allTransactions;
}

std::vector<std::map<std::string, void*>> TransactionManager::getOverdueBooks() {
    std::vector<std::map<std::string, void*>> overdue;
    
    for (auto& transaction : transactions) {
        if (transaction.getTransactionType() == "borrow" && transaction.isOverdue()) {
            // Check if book has been returned
            bool bookReturned = false;
            for (const auto& t : transactions) {
                if (t.getBookId() == transaction.getBookId() && 
                    t.getUserId() == transaction.getUserId() && 
                    t.getTransactionType() == "return" && 
                    t.getTimestamp() > transaction.getTimestamp()) {
                    bookReturned = true;
                    break;
                }
            }
            
            if (!bookReturned) {
                std::map<std::string, void*> item;
                item["transaction"] = &transaction;
                item["user"] = userManager->getUserById(transaction.getUserId());
                item["book"] = bookManager->searchById(transaction.getBookId());
                
                // Calculate days overdue
                std::time_t now = std::time(nullptr);
                std::time_t dueDate = transaction.getDueDate();
                int daysOverdue = static_cast<int>((now - dueDate) / (24 * 60 * 60));
                item["days_overdue"] = reinterpret_cast<void*>(static_cast<intptr_t>(daysOverdue));
                
                overdue.push_back(item);
            }
        }
    }
    
    return overdue;
}