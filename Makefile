CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

SRC = src/main.c src/parser.c src/analytics.c src/ui.c
TARGET = app

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
