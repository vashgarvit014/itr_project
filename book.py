class Book:
    def __init__(self, book_id, title, author, genre, available=True):
        self.book_id = book_id
        self.title = title
        self.author = author
        self.genre = genre
        self.available = available
    
    def __str__(self):
        status = "Available" if self.available else "Not Available"
        return f"ID: {self.book_id}, Title: {self.title}, Author: {self.author}, Genre: {self.genre}, Status: {status}"
    
    def get_details(self):
        return {
            "book_id": self.book_id,
            "title": self.title,
            "author": self.author,
            "genre": self.genre,
            "available": self.available
        }
    
    def update_availability(self, status):
        self.available = status


class BookManager:
    def __init__(self):
        self.books = []
        self.book_id_counter = 1000  # Starting book ID
    
    def add_book(self, title, author, genre):
        book_id = self.book_id_counter
        self.book_id_counter += 1
        new_book = Book(book_id, title, author, genre)
        self.books.append(new_book)
        return book_id
    
    def remove_book(self, book_id):
        for i, book in enumerate(self.books):
            if book.book_id == book_id:
                self.books.pop(i)
                return True
        return False
    
    def search_by_id(self, book_id):
        for book in self.books:
            if book.book_id == book_id:
                return book
        return None
    
    def search_by_title(self, title):
        # Linear search algorithm
        results = []
        for book in self.books:
            if title.lower() in book.title.lower():
                results.append(book)
        return results
    
    def search_by_author(self, author):
        # Linear search algorithm
        results = []
        for book in self.books:
            if author.lower() in book.author.lower():
                results.append(book)
        return results
    
    def search_by_genre(self, genre):
        # Linear search algorithm
        results = []
        for book in self.books:
            if genre.lower() == book.genre.lower():
                results.append(book)
        return results
    
    def get_all_books(self):
        return self.books
    
    def get_available_books(self):
        return [book for book in self.books if book.available]
    
    def sort_books_by_title(self):
        # Bubble sort algorithm
        n = len(self.books)
        for i in range(n):
            for j in range(0, n - i - 1):
                if self.books[j].title > self.books[j + 1].title:
                    self.books[j], self.books[j + 1] = self.books[j + 1], self.books[j]
        return self.books
    
    def sort_books_by_author(self):
        # Selection sort algorithm
        n = len(self.books)
        for i in range(n):
            min_idx = i
            for j in range(i + 1, n):
                if self.books[j].author < self.books[min_idx].author:
                    min_idx = j
            self.books[i], self.books[min_idx] = self.books[min_idx], self.books[i]
        return self.books