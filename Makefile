CC ?= g++
CFLAGS ?= -std=c++11 -Wall -Wextra
TARGET := minirv
SRC := minirv.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
