CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic -Wconversion -Wmissing-prototypes -Iinclude -g -O2
LDFLAGS = -lncurses
SRCS = $(shell find src -name "*.c")
OBJS = $(patsubst %.c, obj/%.o, $(SRCS))
TARGET = bin/snake
.PHONY: all clean run test
all: $(TARGET)
$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
run: all
	./$(TARGET)
test:
	@mkdir -p bin
	$(CC) $(CFLAGS) tests/unit/test_core.c src/core/core.c -o bin/test_core
	./bin/test_core
clean:
	rm -rf obj bin
