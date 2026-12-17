CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET = leftist_heap
OBJECTS = main.o leftist_heap.o benchmark.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.c leftist_heap.h benchmark.h
	$(CC) $(CFLAGS) -c main.c

leftist_heap.o: leftist_heap.c leftist_heap.h
	$(CC) $(CFLAGS) -c leftist_heap.c

benchmark.o: benchmark.c benchmark.h leftist_heap.h
	$(CC) $(CFLAGS) -c benchmark.c

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
