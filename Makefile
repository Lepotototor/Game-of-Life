CC = gcc

CPPFLAGS = -Iinclude
CFLAGS = -std=c99 -pedantic -Wall -Wextra -Wvla -Werror
LDLIBS =  -lncurses

OBJ = main.o game_of_life.o matrix.o
BIN = game_of_life


all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $(LDLIBS) -o $@ $^

%.o : src/%.c
	$(CC) -c $^ $(CPPFLAGS) $(CFLAGS)

debug: CFLAGS += -g -O0 -fsanitize=address
debug: LDFLAGS += -g -O0 -fsanitize=address
debug: $(BIN)

clean:
	$(RM) $(BIN) $(OBJ)

.PHONY: all debug clean
