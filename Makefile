# Makefile for DES CLI Utility
# Supports MinGW-w64 on Windows

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -O2 -std=c99

# Target executable
TARGET = des.exe

# Source files
SOURCES = des-cli.c DES.C IO.C CRUNCH.C GETPASS.C SETUP.C PERMUTE.C \
          RANDBLOC.C ALPHA.C KEYSETUP.C SP.C

# Object files
OBJECTS = $(SOURCES:.c=.o) $(SOURCES:.C=.o)

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build complete! Executable: $(TARGET)"

# Compile C source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C source files (uppercase extension)
%.o: %.C
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	del /Q *.o $(TARGET) 2>nul || rm -f *.o $(TARGET)

# Install (copy to a common location)
install: $(TARGET)
	@if not exist "%USERPROFILE%\bin" mkdir "%USERPROFILE%\bin"
	copy $(TARGET) "%USERPROFILE%\bin\"
	@echo "Installed to %USERPROFILE%\bin\$(TARGET)"

# Test the utility
test: $(TARGET)
	@echo Testing encryption...
	@echo Hello World | $(TARGET) -e -k "testkey123" > test.enc
	@echo Testing decryption...
	@$(TARGET) -d -k "testkey123" < test.enc
	@del test.enc

# Phony targets
.PHONY: all clean install test

