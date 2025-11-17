import hashlib

class User:
    def __init__(self, user_id, name, email, password, role="member"):
        self.user_id = user_id
        self.name = name
        self.email = email
        # Store hashed password for security
        self.password_hash = self._hash_password(password)
        self.role = role  # 'admin' or 'member'
        self.borrowed_books = []  # List of book IDs borrowed by user
    
    def _hash_password(self, password):
        # Simple password hashing using SHA-256
        return hashlib.sha256(password.encode()).hexdigest()
    
    def verify_password(self, password):
        # Verify password by comparing hashes
        return self._hash_password(password) == self.password_hash
    
    def borrow_book(self, book_id):
        if book_id not in self.borrowed_books:
            self.borrowed_books.append(book_id)
            return True
        return False
    
    def return_book(self, book_id):
        if book_id in self.borrowed_books:
            self.borrowed_books.remove(book_id)
            return True
        return False
    
    def get_borrowed_books(self):
        return self.borrowed_books
    
    def __str__(self):
        return f"ID: {self.user_id}, Name: {self.name}, Email: {self.email}, Role: {self.role}"


class UserManager:
    def __init__(self):
        self.users = []
        self.user_id_counter = 100  # Starting user ID
    
    def add_user(self, name, email, password, role="member"):
        # Check if email already exists
        for user in self.users:
            if user.email == email:
                return None  # Email already exists
        
        user_id = self.user_id_counter
        self.user_id_counter += 1
        new_user = User(user_id, name, email, password, role)
        self.users.append(new_user)
        return user_id
    
    def remove_user(self, user_id):
        for i, user in enumerate(self.users):
            if user.user_id == user_id:
                self.users.pop(i)
                return True
        return False
    
    def get_user_by_id(self, user_id):
        for user in self.users:
            if user.user_id == user_id:
                return user
        return None
    
    def get_user_by_email(self, email):
        for user in self.users:
            if user.email == email:
                return user
        return None
    
    def authenticate_user(self, email, password):
        user = self.get_user_by_email(email)
        if user and user.verify_password(password):
            return user
        return None
    
    def get_all_users(self):
        return self.users
    
    def search_users(self, query):
        # Binary search implementation would be inefficient here
        # Using linear search for simplicity
        results = []
        query = query.lower()
        for user in self.users:
            if (query in user.name.lower() or 
                query in user.email.lower()):
                results.append(user)
        return results