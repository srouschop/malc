CC      = cc
CFLAGS  = -Wall -Wextra -std=c99 -D_POSIX_C_SOURCE=200809L
SRCS    = $(wildcard src/*.c)
HDRS    = $(wildcard src/*.h)
STEPS   = step0_repl

.PHONY: all clean

all: $(STEPS)

step0_repl: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

clean:
	rm -f $(STEPS)
