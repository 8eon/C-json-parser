CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O3 -march=native
LDFLAGS = -lm

TARGET = json_parser
BENCHMARK = json_benchmark
SOURCES = main.c json.c
BENCH_SOURCES = benchmark.c json.c
HEADERS = json.h
OBJECTS = $(SOURCES:.c=.o)
BENCH_OBJECTS = $(BENCH_SOURCES:.c=.o)

.PHONY: all clean bench

all: $(TARGET) $(BENCHMARK)

$(TARGET): main.o json.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BENCHMARK): benchmark.o json.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

bench: $(BENCHMARK)
	./$(BENCHMARK)

clean:
	rm -f $(TARGET) $(BENCHMARK) *.o

