import os
import json
from book import BookManager
from user import UserManager
from transaction import TransactionManager

class LibrarySystem:
    def __init__(self):
        self.book_manager = BookManager()
        self.user_manager = UserManager()
        self.transaction_manager = TransactionManager(self.book_manager, self.user_manager)
        self.current_user = None
        self.data_dir = "data"
        
        # Create data directory if it doesn't exist
        if not os.path.exists(self.data_dir):
            os.makedirs(self.data_dir)
        
        # Load data from files
        self.load_data()
    
    def load_data(self):
        """Load data from JSON files"""
        try:
            # Load books
            if os.path.exists(f"{self.data_dir}/books.json"):
                with open(f"{self.data_dir}/books.json", "r") as f:
                    books_data = json.load(f)
                    for book_data in books_data:
                        book = self.book_manager.add_book(
                            book_data["title"], 
                            book_data["author"], 
                            book_data["genre"]
                        )
                        book_obj = self.book_manager.search_by_id(book)
                        if book_obj:
                            book_obj.available = book_data["available"]
            
            # Load users
            if os.path.exists(f"{self.data_dir}/users.json"):
                with open(f"{self.data_dir}/users.json", "r") as f:
                    users_data = json.load(f)
                    for user_data in users_data:
                        user_id = self.user_manager.add_user(
                            user_data["name"],
                            user_data["email"],
                            user_data["password_hash"],  # Note: This is not secure in practice
                            user_data["role"]
                        )
                        user_obj = self.user_manager.get_user_by_id(user_id)
                        if user_obj:
                            user_obj.borrowed_books = user_data["borrowed_books"]
            
            # Load transactions
            if os.path.exists(f"{self.data_dir}/transactions.json"):
                with open(f"{self.data_dir}/transactions.json", "r") as f:
                    transactions_data = json.load(f)
                    # Implementation depends on transaction structure
                    # This is a simplified version
        except Exception as e:
            print(f"Error loading data: {e}")
    
    def save_data(self):
        """Save data to JSON files"""
        try:
            # Save books
            books_data = []
            for book in self.book_manager.get_all_books():
                books_data.append(book.get_details())
            
            with open(f"{self.data_dir}/books.json", "w") as f:
                json.dump(books_data, f, indent=4)
            
            # Save users (simplified for demo)
            users_data = []
            for user in self.user_manager.get_all_users():
                users_data.append({
                    "user_id": user.user_id,
                    "name": user.name,
                    "email": user.email,
                    "password_hash": user.password_hash,
                    "role": user.role,
                    "borrowed_books": user.borrowed_books
                })
            
            with open(f"{self.data_dir}/users.json", "w") as f:
                json.dump(users_data, f, indent=4)
            
            # Save transactions (simplified for demo)
            transactions_data = []
            for transaction in self.transaction_manager.get_all_transactions():
                transactions_data.append({
                    "transaction_id": transaction.transaction_id,
                    "user_id": transaction.user_id,
                    "book_id": transaction.book_id,
                    "transaction_type": transaction.transaction_type,
                    "timestamp": transaction.timestamp.strftime("%Y-%m-%d %H:%M:%S"),
                    "due_date": transaction.due_date.strftime("%Y-%m-%d") if transaction.due_date else None
                })
            
            with open(f"{self.data_dir}/transactions.json", "w") as f:
                json.dump(transactions_data, f, indent=4)
                
            return True
        except Exception as e:
            print(f"Error saving data: {e}")
            return False

    def login(self, email, password):
        """Authenticate user and set current user"""
        user = self.user_manager.authenticate_user(email, password)
        if user:
            self.current_user = user
            return True
        return False
    
    def logout(self):
        """Log out current user"""
        self.current_user = None
    
    def is_admin(self):
        """Check if current user is admin"""
        return self.current_user and self.current_user.role == "admin"
    
    def run(self):
        """Main application loop"""
        while True:
            self.display_menu()
            choice = input("Enter your choice: ")
            
            if choice == "0":
                print("Saving data and exiting...")
                self.save_data()
                break
            
            self.process_menu_choice(choice)
    
    def display_menu(self):
        """Display appropriate menu based on user login status"""
        os.system('cls' if os.name == 'nt' else 'clear')
        print("\n===== LIBRARY MANAGEMENT SYSTEM =====")
        
        if not self.current_user:
            # Login menu
            print("1. Login")
            print("2. Register")
            print("0. Exit")
        else:
            # User is logged in
            print(f"Logged in as: {self.current_user.name} ({self.current_user.role})")
            print("\n--- BOOK OPERATIONS ---")
            print("1. View All Books")
            print("2. Search Books")
            print("3. Borrow a Book")
            print("4. Return a Book")
            print("5. View My Borrowed Books")
            
            if self.is_admin():
                print("\n--- ADMIN OPERATIONS ---")
                print("6. Add New Book")
                print("7. Remove Book")
                print("8. View All Users")
                print("9. View All Transactions")
                print("10. View Overdue Books")
            
            print("\n--- USER ACCOUNT ---")
            print("11. Logout")
            print("0. Exit")
    
    def process_menu_choice(self, choice):
        """Process user menu selection"""
        if not self.current_user:
            # Process login/register menu
            if choice == "1":
                self.login_menu()
            elif choice == "2":
                self.register_menu()
        else:
            # Process main menu
            if choice == "1":
                self.view_all_books()
            elif choice == "2":
                self.search_books_menu()
            elif choice == "3":
                self.borrow_book_menu()
            elif choice == "4":
                self.return_book_menu()
            elif choice == "5":
                self.view_borrowed_books()
            elif choice == "6" and self.is_admin():
                self.add_book_menu()
            elif choice == "7" and self.is_admin():
                self.remove_book_menu()
            elif choice == "8" and self.is_admin():
                self.view_all_users()
            elif choice == "9" and self.is_admin():
                self.view_all_transactions()
            elif choice == "10" and self.is_admin():
                self.view_overdue_books()
            elif choice == "11":
                self.logout()
        
        # Pause to let user read output
        input("\nPress Enter to continue...")
    
    # Login and registration menus
    def login_menu(self):
        """Handle user login"""
        print("\n=== LOGIN ===")
        email = input("Email: ")
        password = input("Password: ")
        
        if self.login(email, password):
            print("Login successful!")
        else:
            print("Invalid email or password.")
    
    def register_menu(self):
        """Handle user registration"""
        print("\n=== REGISTER ===")
        name = input("Name: ")
        email = input("Email: ")
        password = input("Password: ")
        
        user_id = self.user_manager.add_user(name, email, password)
        if user_id:
            print(f"Registration successful! Your user ID is {user_id}")
        else:
            print("Registration failed. Email may already be in use.")
    
    # Book operation menus
    def view_all_books(self):
        """Display all books"""
        print("\n=== ALL BOOKS ===")
        books = self.book_manager.get_all_books()
        if not books:
            print("No books in the library.")
            return
        
        for book in books:
            print(book)
    
    def search_books_menu(self):
        """Search books by different criteria"""
        print("\n=== SEARCH BOOKS ===")
        print("1. Search by Title")
        print("2. Search by Author")
        print("3. Search by Genre")
        
        choice = input("Enter your choice: ")
        
        if choice == "1":
            title = input("Enter title to search: ")
            results = self.book_manager.search_by_title(title)
        elif choice == "2":
            author = input("Enter author to search: ")
            results = self.book_manager.search_by_author(author)
        elif choice == "3":
            genre = input("Enter genre to search: ")
            results = self.book_manager.search_by_genre(genre)
        else:
            print("Invalid choice.")
            return
        
        if not results:
            print("No books found matching your criteria.")
            return
        
        print("\nSearch Results:")
        for book in results:
            print(book)
    
    def borrow_book_menu(self):
        """Handle book borrowing"""
        print("\n=== BORROW A BOOK ===")
        book_id = input("Enter Book ID to borrow: ")
        
        try:
            book_id = int(book_id)
            result = self.transaction_manager.borrow_book(self.current_user.user_id, book_id)
            
            if result["success"]:
                print(result["message"])
                print(f"Due date: {result['due_date'].strftime('%Y-%m-%d')}")
            else:
                print(f"Error: {result['message']}")
        except ValueError:
            print("Invalid Book ID. Please enter a number.")
    
    def return_book_menu(self):
        """Handle book returning"""
        print("\n=== RETURN A BOOK ===")
        
        # Show borrowed books first
        borrowed_books = self.current_user.get_borrowed_books()
        if not borrowed_books:
            print("You have no books to return.")
            return
        
        print("Your borrowed books:")
        for book_id in borrowed_books:
            book = self.book_manager.search_by_id(book_id)
            if book:
                print(book)
        
        book_id = input("Enter Book ID to return: ")
        
        try:
            book_id = int(book_id)
            result = self.transaction_manager.return_book(self.current_user.user_id, book_id)
            
            if result["success"]:
                print(result["message"])
                if result["late_return"]:
                    print("Note: This book was returned after the due date.")
            else:
                print(f"Error: {result['message']}")
        except ValueError:
            print("Invalid Book ID. Please enter a number.")
    
    def view_borrowed_books(self):
        """View books borrowed by current user"""
        print("\n=== MY BORROWED BOOKS ===")
        
        borrowed_books = self.current_user.get_borrowed_books()
        if not borrowed_books:
            print("You have no borrowed books.")
            return
        
        for book_id in borrowed_books:
            book = self.book_manager.search_by_id(book_id)
            if book:
                print(book)
                
                # Show due date
                transaction = self.transaction_manager.get_borrow_transaction(
                    self.current_user.user_id, book_id)
                if transaction:
                    print(f"  Due date: {transaction.due_date.strftime('%Y-%m-%d')}")
                    days_remaining = transaction.get_days_remaining()
                    if days_remaining > 0:
                        print(f"  Days remaining: {days_remaining}")
                    else:
                        print("  OVERDUE!")
    
    # Admin operation menus
    def add_book_menu(self):
        """Add a new book to the library"""
        print("\n=== ADD NEW BOOK ===")
        title = input("Title: ")
        author = input("Author: ")
        genre = input("Genre: ")
        
        book_id = self.book_manager.add_book(title, author, genre)
        print(f"Book added successfully! Book ID: {book_id}")
    
    def remove_book_menu(self):
        """Remove a book from the library"""
        print("\n=== REMOVE BOOK ===")
        book_id = input("Enter Book ID to remove: ")
        
        try:
            book_id = int(book_id)
            if self.book_manager.remove_book(book_id):
                print("Book removed successfully!")
            else:
                print("Book not found.")
        except ValueError:
            print("Invalid Book ID. Please enter a number.")
    
    def view_all_users(self):
        """View all registered users"""
        print("\n=== ALL USERS ===")
        users = self.user_manager.get_all_users()
        
        if not users:
            print("No users registered.")
            return
        
        for user in users:
            print(user)
            print(f"  Borrowed books: {len(user.borrowed_books)}")
    
    def view_all_transactions(self):
        """View all transactions"""
        print("\n=== ALL TRANSACTIONS ===")
        transactions = self.transaction_manager.get_all_transactions()
        
        if not transactions:
            print("No transactions recorded.")
            return
        
        for transaction in transactions:
            print(transaction)
    
    def view_overdue_books(self):
        """View all overdue books"""
        print("\n=== OVERDUE BOOKS ===")
        overdue = self.transaction_manager.get_overdue_books()
        
        if not overdue:
            print("No overdue books.")
            return
        
        for item in overdue:
            print(f"Book: {item['book'].title}")
            print(f"  Borrowed by: {item['user'].name} (ID: {item['user'].user_id})")
            print(f"  Due date: {item['transaction'].due_date.strftime('%Y-%m-%d')}")
            print(f"  Days overdue: {item['days_overdue']}")


if __name__ == "__main__":
    # Create and run the library system
    library = LibrarySystem()
    
    # Add some sample data if the library is empty
    if not library.book_manager.get_all_books():
        print("Adding sample data...")
        
        # Add sample books
        library.book_manager.add_book("The Great Gatsby", "F. Scott Fitzgerald", "Classic")
        library.book_manager.add_book("To Kill a Mockingbird", "Harper Lee", "Fiction")
        library.book_manager.add_book("1984", "George Orwell", "Dystopian")
        library.book_manager.add_book("The Hobbit", "J.R.R. Tolkien", "Fantasy")
        library.book_manager.add_book("Pride and Prejudice", "Jane Austen", "Romance")
        
        # Add sample users
        admin_id = library.user_manager.add_user("Admin User", "admin@library.com", "admin123", "admin")
        user1_id = library.user_manager.add_user("John Doe", "john@example.com", "password123")
        user2_id = library.user_manager.add_user("Jane Smith", "jane@example.com", "password456")
        
        print("Sample data added successfully!")
    
    # Run the application
    library.run()