CXX = clang++
SDK_PATH = $(shell xcrun --show-sdk-path)
CXX_INCLUDE = $(SDK_PATH)/usr/include/c++/v1
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -I$(CXX_INCLUDE)
TARGET = cpu_emulator
SRCDIR = src
OBJDIR = obj

SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

.PHONY: all clean directories

all: directories $(TARGET)

directories:
	@mkdir -p $(OBJDIR)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TARGET) *.bin

test: $(TARGET)
	@echo "Assembling test programs..."
	./$(TARGET) assemble programs/hello.asm hello.bin
	./$(TARGET) assemble programs/timer.asm timer.bin
	./$(TARGET) assemble programs/fibonacci.asm fibonacci.bin
	@echo "\nRunning Hello World:"
	./$(TARGET) run hello.bin
	@echo "\nRunning Timer:"
	./$(TARGET) run timer.bin
	@echo "\nRunning Fibonacci:"
	./$(TARGET) run fibonacci.bin

