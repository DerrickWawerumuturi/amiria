CC = gcc
CFLAGS = -Wall -Wextra -g
LIBS = -lreadline

SRC = main.c shell.c helper_functions.c custom_commands.c
OUT = amiria

all:
	$(CC) $(CFLAGS) $(SRC) $(LIBS) -o $(OUT)

clean:
	rm -f $(OUT)