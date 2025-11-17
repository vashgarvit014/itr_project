#include "data_handler.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sys/stat.h>

DataHandler::DataHandler(BookManager* bm, UserManager* um, TransactionManager* tm, const std::string& dir)
    : bookManager(bm), userManager(um), transactionManager(tm), dataDir(dir) {
    createDataDirectory();
}

DataHandler::~DataHandler() {
    // Nothing to clean up
}

void DataHandler::createDataDirectory() {
    try {
        struct stat info;
        if (stat(dataDir.c_str(), &info) != 0 || !(info.st_mode & S_IFDIR)) {
            // Directory doesn't exist, create it
            #ifdef _WIN32
                _mkdir(dataDir.c_str());
            #else
                mkdir(dataDir.c_str(), 0755);
            #endif
            std::cout << "Created data directory: " << dataDir << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error creating data directory: " << e.what() << std::endl;
    }
}

bool DataHandler::loadData() {
    try {
        // Load books
        std::string booksFile = dataDir + "/books.json";
        struct stat bookInfo;
        if (stat(booksFile.c_str(), &bookInfo) == 0) {
            std::ifstream file(booksFile);
            json booksData = json::parse(file);
            
            for (const auto& bookData : booksData) {
                int bookId = bookManager->addBook(
                    bookData["title"],
                    bookData["author"],
                    bookData["genre"]
                );
                
                Book* book = bookManager->searchById(bookId);
                if (book) {
                    book->setAvailability(bookData["available"]);
                }
            }
            std::cout << "Books loaded successfully." << std::endl;
        }

        // Load users
        std::string usersFile = dataDir + "/users.json";
        struct stat userInfo;
        if (stat(usersFile.c_str(), &userInfo) == 0) {
            std::ifstream file(usersFile);
            json usersData = json::parse(file);
            
            for (const auto& userData : usersData) {
                int userId = userManager->addUser(
                    userData["name"],
                    userData["email"],
                    userData["password_hash"],
                    userData["role"]
                );
                
                User* user = userManager->getUserById(userId);
                if (user) {
                    for (const auto& bookId : userData["borrowed_books"]) {
                        user->borrowBook(bookId);
                    }
                }
            }
            std::cout << "Users loaded successfully." << std::endl;
        }

        // Load transactions
        std::string transactionsFile = dataDir + "/transactions.json";
        struct stat transInfo;
        if (stat(transactionsFile.c_str(), &transInfo) == 0) {
            std::ifstream file(transactionsFile);
            json transactionsData = json::parse(file);
            
            for (const auto& transactionData : transactionsData) {
                int userId = transactionData["user_id"];
                int bookId = transactionData["book_id"];
                std::string type = transactionData["transaction_type"];
                
                if (type == "borrow") {
                    // Create borrow transaction
                    std::map<std::string, std::string> result;
                    if (transactionData.contains("due_date") && !transactionData["due_date"].is_null()) {
                        // Parse due date and create transaction with it
                        std::string dueDateStr = transactionData["due_date"];
                        struct tm dueDate = {};
                        strptime(dueDateStr.c_str(), "%Y-%m-%d", &dueDate);
                        time_t dueTime = mktime(&dueDate);
                        
                        // Manually create transaction
                        Book* book = bookManager->searchById(bookId);
                        User* user = userManager->getUserById(userId);
                        
                        if (book && user) {
                            book->setAvailability(false);
                            user->borrowBook(bookId);
                            
                            // Create transaction with specific ID and timestamp
                            int transactionId = transactionData["transaction_id"];
                            time_t timestamp = 0;
                            
                            if (transactionData.contains("timestamp")) {
                                std::string timestampStr = transactionData["timestamp"];
                                struct tm timeinfo = {};
                                strptime(timestampStr.c_str(), "%Y-%m-%d %H:%M:%S", &timeinfo);
                                timestamp = mktime(&timeinfo);
                            }
                            
                            // Use borrowBook instead of createTransaction
                            transactionManager->borrowBook(userId, bookId);
                        }
                    }
                } else if (type == "return") {
                    // Create return transaction
                    int transactionId = transactionData["transaction_id"];
                    time_t timestamp = 0;
                    
                    if (transactionData.contains("timestamp")) {
                        std::string timestampStr = transactionData["timestamp"];
                        struct tm timeinfo = {};
                        strptime(timestampStr.c_str(), "%Y-%m-%d %H:%M:%S", &timeinfo);
                        timestamp = mktime(&timeinfo);
                    }
                    
                    // Find related borrow transaction
                    Transaction* borrowTransaction = nullptr;
                    for (Transaction* t : transactionManager->getUserTransactions(userId)) {
                        if (t->getBookId() == bookId && t->getTransactionType() == "borrow") {
                            borrowTransaction = t;
                            break;
                        }
                    }
                    
                    if (borrowTransaction) {
                        // Use returnBook instead of createTransaction
                        transactionManager->returnBook(userId, bookId);
                    }
                }
            }
            std::cout << "Transactions loaded successfully." << std::endl;
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading data: " << e.what() << std::endl;
        return false;
    }
}

bool DataHandler::saveData() {
    try {
        createDataDirectory();

        // Save books
        json booksData = json::array();
        for (Book* book : bookManager->getAllBooks()) {
            json bookJson;
            bookJson["book_id"] = book->getBookId();
            bookJson["title"] = book->getTitle();
            bookJson["author"] = book->getAuthor();
            bookJson["genre"] = book->getGenre();
            bookJson["available"] = book->isAvailable();
            booksData.push_back(bookJson);
        }
        
        std::ofstream booksFile(dataDir + "/books.json");
        booksFile << std::setw(4) << booksData << std::endl;
        
        // Save users
        json usersData = json::array();
        for (User* user : userManager->getAllUsers()) {
            json userJson;
            userJson["user_id"] = user->getUserId();
            userJson["name"] = user->getName();
            userJson["email"] = user->getEmail();
            // Use password hash from authentication method instead
            userJson["password_hash"] = ""; // Not secure to save actual hash
            userJson["role"] = user->getRole();
            userJson["borrowed_books"] = user->getBorrowedBooks();
            usersData.push_back(userJson);
        }
        
        std::ofstream usersFile(dataDir + "/users.json");
        usersFile << std::setw(4) << usersData << std::endl;
        
        // Save transactions
        json transactionsData = json::array();
        for (Transaction* transaction : transactionManager->getAllTransactions()) {
            json transactionJson;
            transactionJson["transaction_id"] = transaction->getTransactionId();
            transactionJson["user_id"] = transaction->getUserId();
            transactionJson["book_id"] = transaction->getBookId();
            transactionJson["transaction_type"] = transaction->getTransactionType();
            
            // Format timestamp
            char timeBuffer[26];
            std::time_t timestamp = transaction->getTimestamp();
            struct tm* timeinfo = localtime(&timestamp);
            strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", timeinfo);
            transactionJson["timestamp"] = timeBuffer;
            
            // Format due date
            if (transaction->getTransactionType() == "borrow" && transaction->getDueDate() > 0) {
                char dueBuffer[26];
                std::time_t dueDate = transaction->getDueDate();
                struct tm* dueinfo = localtime(&dueDate);
                strftime(dueBuffer, 26, "%Y-%m-%d", dueinfo);
                transactionJson["due_date"] = dueBuffer;
            } else {
                transactionJson["due_date"] = nullptr;
            }
            
            transactionsData.push_back(transactionJson);
        }
        
        std::ofstream transactionsFile(dataDir + "/transactions.json");
        transactionsFile << std::setw(4) << transactionsData << std::endl;
        
        std::cout << "Data saved successfully!" << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving data: " << e.what() << std::endl;
        return false;
    }
}