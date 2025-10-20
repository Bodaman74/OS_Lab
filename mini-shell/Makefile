CXX = g++
CXXFLAGS = -Wall -g -std=c++11
SOURCES = main.cc command.cc tokenizer.cc
OBJECTS = $(SOURCES:.cc=.o)
TARGET = myshell

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJECTS) $(TARGET) shell.log

.PHONY: clean
