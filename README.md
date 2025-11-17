# Library Management System

A C++ implementation of a library management system that allows for book management, user authentication, and transaction tracking.

## Features

- **Book Management**: Add, remove, search, and sort books by various criteria
- **User Management**: User registration, authentication, and role-based access control
- **Transaction System**: Track book borrowing and returning with due dates
- **Data Persistence**: Save and load data using JSON files
- **Search Algorithms**: Implemented various search and sort algorithms

## Components

- **Book Class**: Manages book information and availability
- **User Class**: Handles user data, authentication, and borrowed books
- **Transaction Class**: Records borrowing and returning activities
- **Data Handler**: Manages data persistence using JSON files

## Requirements

- C++17 or higher
- nlohmann/json library for JSON handling

## Compilation

Use the provided Makefile to compile the project:

```bash
make
```

To clean the project:

```bash
make clean
```

## Usage

After compilation, run the executable:

```bash
./library_system
```

### Default Credentials

- Admin: 
  - Email: admin@library.com
  - Password: admin123

- Regular User:
  - Email: john@example.com
  - Password: password123

## Project Structure

- `book.h/cpp`: Book class and BookManager implementation
- `user.h/cpp`: User class and UserManager implementation
- `transaction.h/cpp`: Transaction class and TransactionManager implementation
- `data_handler.h/cpp`: Data persistence handling
- `main.cpp`: Main application and user interface
- `Makefile`: Compilation instructions

## Data Structures & Algorithms

- **Sorting Algorithms**:
  - Bubble Sort (for sorting books by title)
  - Selection Sort (for sorting books by author)
  
- **Search Algorithms**:
  - Linear search for books and users
  - Binary search for sorted book collections

- **Data Structures**:
  - Vectors for storing collections of books, users, and transactions
  - Maps for efficient ID-based lookups

## Future Enhancements

- Advanced search algorithms
- Book recommendation system
- Fine calculation for overdue books
- Graphical user interface