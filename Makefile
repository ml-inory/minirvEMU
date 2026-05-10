CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra
TARGET := semu
SRC := semu.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
