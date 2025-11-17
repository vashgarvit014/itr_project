#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "book.h"
#include "user.h"
#include "transaction.h"
#include "data_handler.h"

class LibrarySystem {
private:
    BookManager bookManager;
    UserManager userManager;
    TransactionManager transactionManager;
    DataHandler dataHandler;
    User* currentUser;

    void clearScreen() {
        #ifdef _WIN32
            std::system("cls");
        #else
            std::system("clear");
        #endif
    }

public:
    LibrarySystem() : 
        transactionManager(&bookManager, &userManager), 
        dataHandler(&bookManager, &userManager, &transactionManager),
        currentUser(nullptr) {
        dataHandler.loadData();
    }

    ~LibrarySystem() {
        dataHandler.saveData();
    }

    bool login(const std::string& email, const std::string& password) {
        currentUser = userManager.authenticateUser(email, password);
        return currentUser != nullptr;
    }

    void logout() {
        currentUser = nullptr;
    }

    bool isAdmin() const {
        return currentUser && currentUser->getRole() == "admin";
    }

    void run() {
        while (true) {
            displayMenu();
            int choice = getChoice();
            
            if (choice == 0) {
                std::cout << "Saving data and exiting..." << std::endl;
                dataHandler.saveData();
                break;
            }
            
            processMenuChoice(choice);
        }
    }

    void displayMenu() {
        clearScreen();
        std::cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====" << std::endl;
        
        if (!currentUser) {
            // Login menu
            std::cout << "1. Login" << std::endl;
            std::cout << "2. Register" << std::endl;
            std::cout << "0. Exit" << std::endl;
        } else {
            // User is logged in
            std::cout << "Logged in as: " << currentUser->getName() 
                      << " (" << currentUser->getRole() << ")" << std::endl;
            
            std::cout << "\n--- BOOK OPERATIONS ---" << std::endl;
            std::cout << "1. View All Books" << std::endl;
            std::cout << "2. Search Books" << std::endl;
            std::cout << "3. Borrow a Book" << std::endl;
            std::cout << "4. Return a Book" << std::endl;
            std::cout << "5. View My Borrowed Books" << std::endl;
            
            if (isAdmin()) {
                std::cout << "\n--- ADMIN OPERATIONS ---" << std::endl;
                std::cout << "6. Add New Book" << std::endl;
                std::cout << "7. Remove Book" << std::endl;
                std::cout << "8. View All Users" << std::endl;
                std::cout << "9. View All Transactions" << std::endl;
                std::cout << "10. View Overdue Books" << std::endl;
            }
            
            std::cout << "\n--- USER ACCOUNT ---" << std::endl;
            std::cout << "11. Logout" << std::endl;
            std::cout << "0. Exit" << std::endl;
        }
    }

    int getChoice() {
        int choice;
        std::cout << "\nEnter your choice: ";
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        return choice;
    }

    void processMenuChoice(int choice) {
        if (!currentUser) {
            // Process login/register menu
            switch (choice) {
                case 1:
                    loginMenu();
                    break;
                case 2:
                    registerMenu();
                    break;
                default:
                    break;
            }
        } else {
            // Process main menu
            switch (choice) {
                case 1:
                    viewAllBooks();
                    break;
                case 2:
                    searchBooksMenu();
                    break;
                case 3:
                    borrowBookMenu();
                    break;
                case 4:
                    returnBookMenu();
                    break;
                case 5:
                    viewBorrowedBooks();
                    break;
                case 6:
                    if (isAdmin()) addBookMenu();
                    break;
                case 7:
                    if (isAdmin()) removeBookMenu();
                    break;
                case 8:
                    if (isAdmin()) viewAllUsers();
                    break;
                case 9:
                    if (isAdmin()) viewAllTransactions();
                    break;
                case 10:
                    if (isAdmin()) viewOverdueBooks();
                    break;
                case 11:
                    logout();
                    break;
                default:
                    break;
            }
        }
        
        // Pause to let user read output
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }

    // Login and registration menus
    void loginMenu() {
        std::string email, password;
        
        std::cout << "\n=== LOGIN ===" << std::endl;
        std::cout << "Email: ";
        std::getline(std::cin, email);
        std::cout << "Password: ";
        std::getline(std::cin, password);
        
        if (login(email, password)) {
            std::cout << "Login successful!" << std::endl;
        } else {
            std::cout << "Invalid email or password." << std::endl;
        }
    }

    void registerMenu() {
        std::string name, email, password;
        
        std::cout << "\n=== REGISTER ===" << std::endl;
        std::cout << "Name: ";
        std::getline(std::cin, name);
        std::cout << "Email: ";
        std::getline(std::cin, email);
        std::cout << "Password: ";
        std::getline(std::cin, password);
        
        int userId = userManager.addUser(name, email, password);
        if (userId != -1) {
            std::cout << "Registration successful! Your user ID is " << userId << std::endl;
        } else {
            std::cout << "Registration failed. Email may already be in use." << std::endl;
        }
    }

    // Book operation menus
    void viewAllBooks() {
        std::cout << "\n=== ALL BOOKS ===" << std::endl;
        std::vector<Book*> books = bookManager.getAllBooks();
        
        if (books.empty()) {
            std::cout << "No books in the library." << std::endl;
            return;
        }
        
        for (const auto& book : books) {
            std::cout << book->toString() << std::endl;
        }
    }

    void searchBooksMenu() {
        std::cout << "\n=== SEARCH BOOKS ===" << std::endl;
        std::cout << "1. Search by Title" << std::endl;
        std::cout << "2. Search by Author" << std::endl;
        std::cout << "3. Search by Genre" << std::endl;
        
        int choice = getChoice();
        std::string searchTerm;
        std::vector<Book*> results;
        
        switch (choice) {
            case 1:
                std::cout << "Enter title to search: ";
                std::getline(std::cin, searchTerm);
                results = bookManager.searchByTitle(searchTerm);
                break;
            case 2:
                std::cout << "Enter author to search: ";
                std::getline(std::cin, searchTerm);
                results = bookManager.searchByAuthor(searchTerm);
                break;
            case 3:
                std::cout << "Enter genre to search: ";
                std::getline(std::cin, searchTerm);
                results = bookManager.searchByGenre(searchTerm);
                break;
            default:
                std::cout << "Invalid choice." << std::endl;
                return;
        }
        
        if (results.empty()) {
            std::cout << "No books found matching your criteria." << std::endl;
            return;
        }
        
        std::cout << "\nSearch Results:" << std::endl;
        for (const auto& book : results) {
            std::cout << book->toString() << std::endl;
        }
    }

    void borrowBookMenu() {
        std::cout << "\n=== BORROW A BOOK ===" << std::endl;
        std::cout << "Enter Book ID to borrow: ";
        int bookId;
        std::cin >> bookId;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        auto result = transactionManager.borrowBook(currentUser->getUserId(), bookId);
        
        if (result["success"] == "true") {
            std::cout << result["message"] << std::endl;
            std::cout << "Due date: " << result["due_date"] << std::endl;
        } else {
            std::cout << "Error: " << result["message"] << std::endl;
        }
    }

    void returnBookMenu() {
        std::cout << "\n=== RETURN A BOOK ===" << std::endl;
        
        // Show borrowed books first
        std::vector<int> borrowedBooks = currentUser->getBorrowedBooks();
        if (borrowedBooks.empty()) {
            std::cout << "You have no books to return." << std::endl;
            return;
        }
        
        std::cout << "Your borrowed books:" << std::endl;
        for (int bookId : borrowedBooks) {
            Book* book = bookManager.searchById(bookId);
            if (book) {
                std::cout << book->toString() << std::endl;
            }
        }
        
        std::cout << "Enter Book ID to return: ";
        int bookId;
        std::cin >> bookId;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        auto result = transactionManager.returnBook(currentUser->getUserId(), bookId);
        
        if (result["success"] == "true") {
            std::cout << result["message"] << std::endl;
            if (result["late_return"] == "true") {
                std::cout << "Note: This book was returned after the due date." << std::endl;
            }
        } else {
            std::cout << "Error: " << result["message"] << std::endl;
        }
    }

    void viewBorrowedBooks() {
        std::cout << "\n=== MY BORROWED BOOKS ===" << std::endl;
        
        std::vector<int> borrowedBooks = currentUser->getBorrowedBooks();
        if (borrowedBooks.empty()) {
            std::cout << "You have no borrowed books." << std::endl;
            return;
        }
        
        for (int bookId : borrowedBooks) {
            Book* book = bookManager.searchById(bookId);
            if (book) {
                std::cout << book->toString() << std::endl;
                
                // Show due date
                Transaction* transaction = transactionManager.getBorrowTransaction(
                    currentUser->getUserId(), bookId);
                if (transaction) {
                    // Format due date
                    char dueBuffer[26];
                    std::time_t dueDate = transaction->getDueDate();
                    struct tm* dueinfo = localtime(&dueDate);
                    strftime(dueBuffer, 26, "%Y-%m-%d", dueinfo);
                    
                    std::cout << "  Due date: " << dueBuffer << std::endl;
                    
                    int daysRemaining = transaction->getDaysRemaining();
                    if (daysRemaining > 0) {
                        std::cout << "  Days remaining: " << daysRemaining << std::endl;
                    } else {
                        std::cout << "  OVERDUE!" << std::endl;
                    }
                }
            }
        }
    }

    // Admin operation menus
    void addBookMenu() {
        std::string title, author, genre;
        
        std::cout << "\n=== ADD NEW BOOK ===" << std::endl;
        std::cout << "Title: ";
        std::getline(std::cin, title);
        std::cout << "Author: ";
        std::getline(std::cin, author);
        std::cout << "Genre: ";
        std::getline(std::cin, genre);
        
        int bookId = bookManager.addBook(title, author, genre);
        std::cout << "Book added successfully! Book ID: " << bookId << std::endl;
    }

    void removeBookMenu() {
        std::cout << "\n=== REMOVE BOOK ===" << std::endl;
        std::cout << "Enter Book ID to remove: ";
        int bookId;
        std::cin >> bookId;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        if (bookManager.removeBook(bookId)) {
            std::cout << "Book removed successfully!" << std::endl;
        } else {
            std::cout << "Book not found." << std::endl;
        }
    }

    void viewAllUsers() {
        std::cout << "\n=== ALL USERS ===" << std::endl;
        std::vector<User*> users = userManager.getAllUsers();
        
        if (users.empty()) {
            std::cout << "No users registered." << std::endl;
            return;
        }
        
        for (const auto& user : users) {
            std::cout << user->toString() << std::endl;
            std::cout << "  Borrowed books: " << user->getBorrowedBooks().size() << std::endl;
        }
    }

    void viewAllTransactions() {
        std::cout << "\n=== ALL TRANSACTIONS ===" << std::endl;
        std::vector<Transaction*> transactions = transactionManager.getAllTransactions();
        
        if (transactions.empty()) {
            std::cout << "No transactions recorded." << std::endl;
            return;
        }
        
        for (const auto& transaction : transactions) {
            std::cout << transaction->toString() << std::endl;
        }
    }

    void viewOverdueBooks() {
        std::cout << "\n=== OVERDUE BOOKS ===" << std::endl;
        auto overdue = transactionManager.getOverdueBooks();
        
        if (overdue.empty()) {
            std::cout << "No overdue books." << std::endl;
            return;
        }
        
        for (const auto& item : overdue) {
            Transaction* transaction = static_cast<Transaction*>(item.at("transaction"));
            User* user = static_cast<User*>(item.at("user"));
            Book* book = static_cast<Book*>(item.at("book"));
            int daysOverdue = reinterpret_cast<intptr_t>(item.at("days_overdue"));
            
            std::cout << "Book: " << book->getTitle() << std::endl;
            std::cout << "  Borrowed by: " << user->getName() << " (ID: " << user->getUserId() << ")" << std::endl;
            
            // Format due date
            char dueBuffer[26];
            std::time_t dueDate = transaction->getDueDate();
            struct tm* dueinfo = localtime(&dueDate);
            strftime(dueBuffer, 26, "%Y-%m-%d", dueinfo);
            
            std::cout << "  Due date: " << dueBuffer << std::endl;
            std::cout << "  Days overdue: " << daysOverdue << std::endl;
        }
    }

    void addSampleData() {
        if (bookManager.getAllBooks().empty()) {
            std::cout << "Adding sample data..." << std::endl;
            
            // Add sample books
            bookManager.addBook("The Great Gatsby", "F. Scott Fitzgerald", "Classic");
            bookManager.addBook("To Kill a Mockingbird", "Harper Lee", "Fiction");
            bookManager.addBook("1984", "George Orwell", "Dystopian");
            bookManager.addBook("The Hobbit", "J.R.R. Tolkien", "Fantasy");
            bookManager.addBook("Pride and Prejudice", "Jane Austen", "Romance");
            
            // Add sample users
            int adminId = userManager.addUser("Admin User", "admin@library.com", "admin123", "admin");
            int user1Id = userManager.addUser("John Doe", "john@example.com", "password123");
            int user2Id = userManager.addUser("Jane Smith", "jane@example.com", "password456");
            
            std::cout << "Sample data added successfully!" << std::endl;
        }
    }
};

int main() {
    LibrarySystem library;
    
    // Add sample data if the library is empty
    library.addSampleData();
    
    // Run the application
    library.run();
    
    return 0;
}