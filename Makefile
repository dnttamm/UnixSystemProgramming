# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99     # Enable warnings and use C99 standard
LDFLAGS = -lm                       # Link with math library
TARGET = prime                     # Executable name

# Source and object files
SRC = main.c utils.c
OBJ = $(SRC:.c=.o)

# Declare 'all' and 'clean' as phony targets
.PHONY: all clean

# Default target to build the program
all: $(TARGET)

# Link object files to create the final binary
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Remove all build artifacts
clean:
	rm -f $(OBJ) $(TARGET)
