CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = terminal

SRCS = main.cpp Entry.cpp Directory.cpp SingleLineFile.cpp MultiLineFile.cpp Terminal.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
