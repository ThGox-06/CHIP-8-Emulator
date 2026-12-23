CC := gcc
CFLAGS := -Wall -Wextra -g -std=c17 $(shell pkg-config --cflags raylib) -MMD -MP
LDLIBS := $(shell pkg-config --libs raylib)
.PHONY: clean

SRC := chip8.c main.c
OBJ := $(SRC:.c=.o)

chip8: $(OBJ)
	$(CC) $^ $(LDLIBS) -o $@

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

clean:
	rm -f chip8 $(OBJ)

-include $(OBJ:.o=.d)

ROM=rom/test.ch8
HEX=test.txt

hexConv:
	sed 's/#.*//' $(HEX) | xxd -r -p > $(ROM)
