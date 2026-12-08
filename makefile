
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = APC.out

SOURCES = main.c list.c addition.c subtraction.c multiplication.c division.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
