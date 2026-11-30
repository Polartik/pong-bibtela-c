# Makefile para o Projeto Pong Interativo (ANSI C + bibtela)

CC = gcc
CFLAGS = -ansi -Wall -Wextra -pedantic -O2
SRCS = main.c bibtela.c

ifeq ($(OS),Windows_NT)
    TARGET = pong.exe
    LDFLAGS = -static -lpdcurses -lm
    RM = del /Q
else
    TARGET = pong
    LDFLAGS = -lncurses -lm
    RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRCS) bibtela.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	$(RM) $(TARGET) *.o

.PHONY: all clean
