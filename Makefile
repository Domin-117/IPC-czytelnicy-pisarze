CC = cc
CFLAGS = -Wall
TARGET = czypis.out
SRC = czypis.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean