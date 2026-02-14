CC = gcc
CFLAGS = -Wall -Wextra -g
OUT = inverted_search
SRC = *.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
