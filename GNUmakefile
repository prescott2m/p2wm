OUT ?= p2wm
PREFIX ?= /usr/local

# compiler and options
CC := clang
CFLAGS := -O2 -std=c99 -Isrc -Wall -Wextra -pedantic -Wno-newline-eof

CFILES := $(shell find src -type f -name '*.c')
OBJECTS := $(CFILES:.c=.o)

all: $(OUT)

$(OUT): $(OBJECTS)
	$(CC) $(OBJECTS) -lX11 -o $(OUT)
    
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(OUT)

install:
	install -m 755 $(OUT) $(PREFIX)/bin

run:
	DISPLAY=:1 ./$(OUT)