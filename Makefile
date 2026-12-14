CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic

DIR = main-project

SOURCES = $(DIR)/main.cpp \
          $(DIR)/file_reader.cpp \
          $(DIR)/exchange.cpp \
          $(DIR)/sorting.cpp

HEADERS = $(wildcard $(DIR)/*.h)

TARGET = $(DIR)/lab8

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	cd $(DIR) && ./lab8

clean:
	rm -f $(TARGET)

.PHONY: run clean