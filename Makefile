CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -Isrc -D_POSIX_C_SOURCE=200809L
LDLIBS = -lncurses

SRCS = $(wildcard src/*.c)
HDRS = $(wildcard src/*.h)
OBJS = $(SRCS:.c=.o)
TARGET = tetris
ARCHIVE = $(TARGET).tar.gz

.PHONY: all clean run archive

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

archive: $(SRCS) $(HDRS) Makefile
	tar -czf $(ARCHIVE) $^

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) $(ARCHIVE)
