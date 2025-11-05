CXX := g++
CXXFLAGS := -std=gnu++17 -Wall -Wextra -Wpedantic -O2

TARGET := calc
SRC := src/main.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) testcases.txt

clean:
	rm -f $(TARGET)
