from datetime import datetime, timedelta

class Transaction:
    def __init__(self, transaction_id, user_id, book_id, transaction_type, timestamp=None):
        self.transaction_id = transaction_id
        self.user_id = user_id
        self.book_id = book_id
        self.transaction_type = transaction_type  # 'borrow' or 'return'
        self.timestamp = timestamp if timestamp else datetime.now()
        self.due_date = self.timestamp + timedelta(days=14) if transaction_type == 'borrow' else None
    
    def __str__(self):
        transaction_str = f"ID: {self.transaction_id}, User: {self.user_id}, Book: {self.book_id}, Type: {self.transaction_type}, Date: {self.timestamp.strftime('%Y-%m-%d %H:%M')}"
        if self.due_date:
            transaction_str += f", Due: {self.due_date.strftime('%Y-%m-%d')}"
        return transaction_str
    
    def is_overdue(self):
        if self.transaction_type == 'borrow' and self.due_date:
            return datetime.now() > self.due_date
        return False
    
    def get_days_remaining(self):
        if self.transaction_type == 'borrow' and self.due_date:
            delta = self.due_date - datetime.now()
            return max(0, delta.days)
        return 0


class TransactionManager:
    def __init__(self, book_manager, user_manager):
        self.transactions = []
        self.transaction_id_counter = 10000  # Starting transaction ID
        self.book_manager = book_manager
        self.user_manager = user_manager
    
    def borrow_book(self, user_id, book_id):
        # Check if user exists
        user = self.user_manager.get_user_by_id(user_id)
        if not user:
            return {"success": False, "message": "User not found"}
        
        # Check if book exists and is available
        book = self.book_manager.search_by_id(book_id)
        if not book:
            return {"success": False, "message": "Book not found"}
        
        if not book.available:
            return {"success": False, "message": "Book is not available for borrowing"}
        
        # Create transaction
        transaction_id = self.transaction_id_counter
        self.transaction_id_counter += 1
        transaction = Transaction(transaction_id, user_id, book_id, 'borrow')
        self.transactions.append(transaction)
        
        # Update book availability
        book.update_availability(False)
        
        # Update user's borrowed books
        user.borrow_book(book_id)
        
        return {
            "success": True, 
            "message": "Book borrowed successfully", 
            "transaction_id": transaction_id,
            "due_date": transaction.due_date
        }
    
    def return_book(self, user_id, book_id):
        # Check if user exists
        user = self.user_manager.get_user_by_id(user_id)
        if not user:
            return {"success": False, "message": "User not found"}
        
        # Check if book exists
        book = self.book_manager.search_by_id(book_id)
        if not book:
            return {"success": False, "message": "Book not found"}
        
        # Check if user has borrowed this book
        if book_id not in user.borrowed_books:
            return {"success": False, "message": "This book was not borrowed by this user"}
        
        # Create return transaction
        transaction_id = self.transaction_id_counter
        self.transaction_id_counter += 1
        transaction = Transaction(transaction_id, user_id, book_id, 'return')
        self.transactions.append(transaction)
        
        # Update book availability
        book.update_availability(True)
        
        # Update user's borrowed books
        user.return_book(book_id)
        
        # Check if book is returned late
        borrow_transaction = self.get_borrow_transaction(user_id, book_id)
        is_late = borrow_transaction and borrow_transaction.is_overdue()
        
        return {
            "success": True, 
            "message": "Book returned successfully", 
            "transaction_id": transaction_id,
            "late_return": is_late
        }
    
    def get_borrow_transaction(self, user_id, book_id):
        # Find the most recent borrow transaction for this user and book
        for transaction in reversed(self.transactions):
            if (transaction.user_id == user_id and 
                transaction.book_id == book_id and 
                transaction.transaction_type == 'borrow'):
                return transaction
        return None
    
    def get_user_transactions(self, user_id):
        return [t for t in self.transactions if t.user_id == user_id]
    
    def get_book_transactions(self, book_id):
        return [t for t in self.transactions if t.book_id == book_id]
    
    def get_all_transactions(self):
        return self.transactions
    
    def get_overdue_books(self):
        overdue = []
        for transaction in self.transactions:
            if transaction.transaction_type == 'borrow' and transaction.is_overdue():
                # Check if book has been returned
                book_returned = False
                for t in self.transactions:
                    if (t.book_id == transaction.book_id and 
                        t.user_id == transaction.user_id and 
                        t.transaction_type == 'return' and 
                        t.timestamp > transaction.timestamp):
                        book_returned = True
                        break
                
                if not book_returned:
                    overdue.append({
                        'transaction': transaction,
                        'user': self.user_manager.get_user_by_id(transaction.user_id),
                        'book': self.book_manager.search_by_id(transaction.book_id),
                        'days_overdue': (datetime.now() - transaction.due_date).days
                    })
        
        return overdue