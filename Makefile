CC = gcc
FLAGS = -Wall -Wextra -pedantic
CFLAGS = $(FLAGS) -g -O2
LFLAGS = $(FLAGS) -L/usr/local/lib -lraylib -lm -lX11

SRC = spring.c
OBJ = $(SRC:.c=.o)

sp: $(OBJ)
	$(CC) $(OBJ) -o sp $(LFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) sp
