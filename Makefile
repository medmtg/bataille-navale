CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)
HEADERS = $(wildcard include/*.h)
EXEC    = bataille_navale

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# Chaque objet depend de tous les en-tetes : simple et jamais de build perime
src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# mingw32-make sous Windows utilise cmd.exe (pas de rm ni de ./)
ifeq ($(OS),Windows_NT)
run: $(EXEC)
	$(EXEC).exe

clean:
	-del /Q src\*.o $(EXEC).exe 2>NUL
else
run: $(EXEC)
	./$(EXEC)

clean:
	rm -f src/*.o $(EXEC)
endif

.PHONY: all run clean
