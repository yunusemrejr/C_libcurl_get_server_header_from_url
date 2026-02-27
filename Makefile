# HTTP Header Inspector Makefile
# Copyright (c) 2022-2026 YUNUS EMRE VURGUN

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS = -lcurl
TARGET = httpheader
SRC = main.c
OBJ = $(SRC:.c=.o)

# Installation directories
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
MANDIR = $(PREFIX)/share/man/man1

# Colors for output
COLOR_RESET = \033[0m
COLOR_GREEN = \033[32m
COLOR_BLUE = \033[34m
COLOR_YELLOW = \033[33m

.PHONY: all clean install uninstall help test

all: $(TARGET)
	@echo "$(COLOR_GREEN)✓ Build complete!$(COLOR_RESET)"
	@echo "$(COLOR_BLUE)Run './$(TARGET) --help' for usage information$(COLOR_RESET)"

$(TARGET): $(OBJ)
	@echo "$(COLOR_YELLOW)Linking $(TARGET)...$(COLOR_RESET)"
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	@echo "$(COLOR_YELLOW)Compiling $<...$(COLOR_RESET)"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(COLOR_YELLOW)Cleaning build artifacts...$(COLOR_RESET)"
	rm -f $(OBJ) $(TARGET)
	@echo "$(COLOR_GREEN)✓ Clean complete!$(COLOR_RESET)"

install: $(TARGET)
	@echo "$(COLOR_YELLOW)Installing $(TARGET) to $(BINDIR)...$(COLOR_RESET)"
	install -d $(BINDIR)
	install -m 755 $(TARGET) $(BINDIR)
	@echo "$(COLOR_GREEN)✓ Installation complete!$(COLOR_RESET)"
	@echo "$(COLOR_BLUE)You can now run '$(TARGET)' from anywhere$(COLOR_RESET)"

uninstall:
	@echo "$(COLOR_YELLOW)Uninstalling $(TARGET)...$(COLOR_RESET)"
	rm -f $(BINDIR)/$(TARGET)
	@echo "$(COLOR_GREEN)✓ Uninstall complete!$(COLOR_RESET)"

test: $(TARGET)
	@echo "$(COLOR_BLUE)Running basic tests...$(COLOR_RESET)"
	@echo "$(COLOR_YELLOW)Test 1: Version check$(COLOR_RESET)"
	./$(TARGET) --version
	@echo ""
	@echo "$(COLOR_YELLOW)Test 2: Help output$(COLOR_RESET)"
	./$(TARGET) --help
	@echo ""
	@echo "$(COLOR_YELLOW)Test 3: Fetch headers from example.com$(COLOR_RESET)"
	./$(TARGET) https://example.com
	@echo ""
	@echo "$(COLOR_GREEN)✓ Tests complete!$(COLOR_RESET)"

help:
	@echo "HTTP Header Inspector - Makefile Help"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build the application"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make install      - Install to $(BINDIR) (may require sudo)"
	@echo "  make uninstall    - Remove from $(BINDIR) (may require sudo)"
	@echo "  make test         - Run basic tests"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Variables:"
	@echo "  PREFIX            - Installation prefix (default: /usr/local)"
	@echo "  CC                - C compiler (default: gcc)"
	@echo ""
	@echo "Examples:"
	@echo "  make"
	@echo "  make install PREFIX=~/.local"
	@echo "  make CC=clang"
