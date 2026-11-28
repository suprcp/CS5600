CC = gcc
CFLAGS = -Wall -Wextra -O2
PROGS = mystat myls mytail myfind

all: $(PROGS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(PROGS)
