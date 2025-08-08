# Makefile

CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -O2 -Iinclude -MMD -MP
LDFLAGS =
BIN     = app

SRC = \
  src/main.c \
  src/app.c \
  src/menus.c \
  src/seating.c \
  src/trips.c \
  src/io.c \
  src/validate.c \
  src/ui.c \
  src/compat.c \
  src/roster.c

OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

.PHONY: all clean run

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $@

# Generic rule for any C file in src/
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	mkdir -p data
	./$(BIN)

clean:
	rm -f $(OBJ) $(DEP) $(BIN)

# Auto-generated header dependencies
-include $(DEP)
