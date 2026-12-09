CC = gcc
CFLAGS = -Wall
LDFLAGS = -pthread

all: message message2

message: texting.c
	$(CC) $(CFLAGS) -o message texting.c $(LDFLAGS)

message2: texting_2.c
	$(CC) $(CFLAGS) -o message2 texting_2.c $(LDFLAGS)

clean:
	rm -f message message2

.PHONY: all clean