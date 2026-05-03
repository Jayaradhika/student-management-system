# Makefile for Student Management System

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = sms
SRC      = student_management.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) students.dat

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
