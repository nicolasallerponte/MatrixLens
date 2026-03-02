# Compiler settings
CC = gcc
# -O3 for maximum optimization, -pthread for future-proofing, -Iinclude to find headers
CFLAGS = -Wall -Wextra -O3 -Iinclude -pthread
LDFLAGS = -pthread -lm

# Directory structure
SRC_DIR = src
INC_DIR = include
OBJ_DIR = build
BIN_DIR = bin

# Files logic
# Finds all .c files in src/
SOURCES = $(wildcard $(SRC_DIR)/*.c)
# Replaces src/file.c with build/file.o
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
# Final executable name
TARGET  = $(BIN_DIR)/matrix_lens

# Default rule
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) -o $@ $^ $(LDFLAGS)
	@echo "Build successful: $(TARGET)"

# Compile source files into object files
# Each .o depends on its .c and all .h files in include/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(wildcard $(INC_DIR)/*.h)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Utility to clean the environment
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Environment cleaned."

# Run a quick test benchmark
test: all
	./$(TARGET) 512 32 32 8

.PHONY: all clean test