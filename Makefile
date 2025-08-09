# Makefile for Snake game

CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = snake
SOURCES = main.c
LIBS = -lncurses -ltinfo

# Default target
$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES) $(LIBS)

# Clean compiled files
clean:
	rm -f $(TARGET)

# Phony targets
.PHONY: clean
