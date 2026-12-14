CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic

DIR = main-project
TEST_DIR = unit-test-project

SOURCES = $(DIR)/main.cpp \
          $(DIR)/file_reader.cpp \
          $(DIR)/exchange.cpp \
          $(DIR)/sorting.cpp \
          $(DIR)/process.cpp

HEADERS = $(wildcard $(DIR)/*.h)

TARGET = $(DIR)/lab9
TEST_TARGET = $(TEST_DIR)/tests

TEST_SOURCES = $(TEST_DIR)/unit-test-project.cpp \
               $(DIR)/process.cpp

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) -o $(TEST_TARGET)

run: $(TARGET)
	cd $(DIR) && ./lab9

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: run test clean