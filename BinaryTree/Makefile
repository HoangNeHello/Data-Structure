CXX = g++
CXXFLAGS = -Wall 
TARGET = BinaryTree
SRC = BinaryTree.cpp

$(TARGET) : $(SRC)
	$(CXX)  $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean