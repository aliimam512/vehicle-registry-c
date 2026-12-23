CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = vehicle_registry

all: $(TARGET)

$(TARGET): main.o file.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o file.o

main.o: main.c main.h file.h
	$(CC) $(CFLAGS) -c main.c

file.o: file.c file.h main.h
	$(CC) $(CFLAGS) -c file.c

clean:
	rm -f $(TARGET) main.o file.o

.PHONY: all clean
