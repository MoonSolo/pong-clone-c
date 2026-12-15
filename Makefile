CC     := gcc
CFLAGS := -Wall -Wextra -std=c11 -O2 $(shell pkg-config --cflags sdl2)
LDLIBS := $(shell pkg-config --libs sdl2) -lm
SRC    := $(wildcard src/*.c)
HDR    := $(wildcard src/*.h)
TARGET := pong

all: $(TARGET)

$(TARGET): $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
