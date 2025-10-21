# EECS 348 Lab 8 Makefile
#
# This Makefile compiles both C programs for the lab.
#
# Targets:
#   all     (default) Compiles both 'scores' and 'temp'
#   scores  Compiles the football score program
#   temp    Compiles the temperature conversion program
#   clean   Removes compiled executables

# Define the C compiler to use
CC = gcc

# Define compiler flags:
# -Wall: Enable all warnings
# -g:    Include debugging information
# -std=c99: Use the C99 standard
CFLAGS = -Wall -g -std=c99

# The default target 'all' depends on both executables
all: scores temp

# Rule to build the 'scores' executable
# It depends on its source file, score_possibilities.c
scores: score_possibilities.c
	$(CC) $(CFLAGS) -o scores score_possibilities.c

# Rule to build the 'temp' executable
# It depends on its source file, temperature_conversion.c
temp: temperature_conversion.c
	$(CC) $(CFLAGS) -o temp temperature_conversion.c

# Rule to clean up the directory
# .PHONY ensures 'clean' runs even if a file named 'clean' exists
.PHONY: clean
clean:
	rm -f scores temp