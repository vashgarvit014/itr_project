CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Source files
SRCS = book.cpp user.cpp transaction.cpp data_handler.cpp main.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = library_system

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

# Dependencies
book.o: book.cpp book.h
user.o: user.cpp user.h
transaction.o: transaction.cpp transaction.h book.h user.h
data_handler.o: data_handler.cpp data_handler.h book.h user.h transaction.h
main.o: main.cpp book.h user.h transaction.h data_handler.h

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run