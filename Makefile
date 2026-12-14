CC = gcc
CFLAGS = -Wall -Wextra -g

# Target executable and source files
TARGET = app
SRCS = main.c utils.c
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link object files into final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile .c files into .o object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Remove compiled files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean