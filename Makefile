CXX = clang++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -pthread
TARGET = thread_pool_app
SOURCES = main.cpp
HEADERS = thread_pool.hpp producer_consumer.hpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean
