CC     = cc
CFLAGS = -Wall -Wextra -std=c99 -D_POSIX_C_SOURCE=200809L

STEPS = step0_repl step1_read_print

.PHONY: all clean

all: $(STEPS)

$(STEPS): %:
	$(CC) $(CFLAGS) -I src/$@ -o $@ $(wildcard src/$@/*.c)

clean:
	rm -f $(STEPS)
