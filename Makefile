# Simple Makefile for SIC Assembler Pass 1
# Builds an executable named 'project1' as required by the grader.

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11

TARGET  = project1

SRCS    = main.c \
          filehandler.c \
          insertsymbol.c \
          printsymbols.c \
          symbolexists.c \
          brenhelper.c \
          destroysymboltable.c

OBJS    = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile step (one per .c)
%.o: %.c headers.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
