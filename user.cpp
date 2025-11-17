#include "user.h"
#include <sstream>
#include <algorithm>
#include <functional>
#include <iomanip>

// Simple SHA-256 hash simulation (not secure for production)
std::string User::hashPassword(const std::string& password) const {
    std::hash<std::string> hasher;
    size_t hash = hasher(password);
    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hash;
    return ss.str();
}

// User class implementation
User::User(int userId, const std::string& name, const std::string& email, 
           const std::string& password, const std::string& role)
    : userId(userId), name(name), email(email), role(role) {
    passwordHash = hashPassword(password);
}

int User::getUserId() const {
    return userId;
}

std::string User::getName() const {
    return name;
}

std::string User::getEmail() const {
    return email;
}

std::string User::getRole() const {
    return role;
}

std::vector<int> User::getBorrowedBooks() const {
    return borrowedBooks;
}

bool User::verifyPassword(const std::string& password) const {
    return hashPassword(password) == passwordHash;
}

bool User::borrowBook(int bookId) {
    // Check if book is already borrowed
    if (std::find(borrowedBooks.begin(), borrowedBooks.end(), bookId) != borrowedBooks.end()) {
        return false;
    }
    borrowedBooks.push_back(bookId);
    return true;
}

bool User::returnBook(int bookId) {
    auto it = std::find(borrowedBooks.begin(), borrowedBooks.end(), bookId);
    if (it != borrowedBooks.end()) {
        borrowedBooks.erase(it);
        return true;
    }
    return false;
}

std::string User::toString() const {
    std::stringstream ss;
    ss << "ID: " << userId << ", Name: " << name << ", Email: " << email << ", Role: " << role;
    return ss.str();
}

// UserManager class implementation
UserManager::UserManager() : userIdCounter(100) {}

int UserManager::addUser(const std::string& name, const std::string& email, 
                        const std::string& password, const std::string& role) {
    // Check if email already exists
    for (const auto& user : users) {
        if (user.getEmail() == email) {
            return -1; // Email already exists
        }
    }
    
    int userId = userIdCounter++;
    users.emplace_back(userId, name, email, password, role);
    return userId;
}

bool UserManager::removeUser(int userId) {
    auto it = std::find_if(users.begin(), users.end(), 
                          [userId](const User& user) { return user.getUserId() == userId; });
    
    if (it != users.end()) {
        users.erase(it);
        return true;
    }
    return false;
}

User* UserManager::getUserById(int userId) {
    for (auto& user : users) {
        if (user.getUserId() == userId) {
            return &user;
        }
    }
    return nullptr;
}

User* UserManager::getUserByEmail(const std::string& email) {
    for (auto& user : users) {
        if (user.getEmail() == email) {
            return &user;
        }
    }
    return nullptr;
}

User* UserManager::authenticateUser(const std::string& email, const std::string& password) {
    User* user = getUserByEmail(email);
    if (user && user->verifyPassword(password)) {
        return user;
    }
    return nullptr;
}

std::vector<User*> UserManager::getAllUsers() {
    std::vector<User*> allUsers;
    for (auto& user : users) {
        allUsers.push_back(&user);
    }
    return allUsers;
}

std::vector<User*> UserManager::searchUsers(const std::string& query) {
    std::vector<User*> results;
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);
    
    for (auto& user : users) {
        std::string userName = user.getName();
        std::string userEmail = user.getEmail();
        
        std::transform(userName.begin(), userName.end(), userName.begin(), ::tolower);
        std::transform(userEmail.begin(), userEmail.end(), userEmail.begin(), ::tolower);
        
        if (userName.find(lowerQuery) != std::string::npos || 
            userEmail.find(lowerQuery) != std::string::npos) {
            results.push_back(&user);
        }
    }
    return results;
}