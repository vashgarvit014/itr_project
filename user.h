#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <functional>

class User {
private:
    int userId;
    std::string name;
    std::string email;
    std::string passwordHash;
    std::string role;
    std::vector<int> borrowedBooks;

    std::string hashPassword(const std::string& password) const;

public:
    User(int userId, const std::string& name, const std::string& email, 
         const std::string& password, const std::string& role = "member");
    
    // Getters
    int getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getRole() const;
    std::vector<int> getBorrowedBooks() const;
    
    // Password verification
    bool verifyPassword(const std::string& password) const;
    
    // Book borrowing operations
    bool borrowBook(int bookId);
    bool returnBook(int bookId);
    
    // Display user details
    std::string toString() const;
};

class UserManager {
private:
    std::vector<User> users;
    int userIdCounter;

public:
    UserManager();
    
    // User operations
    int addUser(const std::string& name, const std::string& email, 
                const std::string& password, const std::string& role = "member");
    bool removeUser(int userId);
    
    // Search operations
    User* getUserById(int userId);
    User* getUserByEmail(const std::string& email);
    
    // Authentication
    User* authenticateUser(const std::string& email, const std::string& password);
    
    // Get all users
    std::vector<User*> getAllUsers();
    
    // Search users
    std::vector<User*> searchUsers(const std::string& query);
};

#endif // USER_H