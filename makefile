CC      = gcc
CFLAGS  = -Wall -Wextra -g
LDFLAGS = -pthread

.PHONY: all test sanitize sanitizethread clean

all: enseash

enseash: enseash.c enseash.h
	$(CC) $(CFLAGS) -o enseash enseash.c $(LDFLAGS)

clean:
	rm -f enseash *.o