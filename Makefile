CC = gcc
CFLAGS = -Iinclude -Wall -Wextra
SRC = main.c src/*.c
TARGET = build/main
all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
