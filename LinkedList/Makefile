CXX = g++
CXXFLAGS = -Wall 
TARGET = LinkedList
SRC = LinkedList.cpp

$(TARGET) : $(SRC)
	$(CXX)  $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean