CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O3 -march=native
LDFLAGS = -lm

TARGET = json_parser
SOURCES = main.c json.c
HEADERS = json.h
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)

