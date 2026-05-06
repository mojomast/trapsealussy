CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = trapseal
SRC = main.c trapseal.c
TEST_SRC = test_trapseal.c trapseal.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRC) trapseal.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

test: $(TEST_SRC) trapseal.h greatest.h
	$(CC) $(CFLAGS) -o test_runner $(TEST_SRC)
	./test_runner

clean:
	rm -f $(TARGET) test_runner *.o
