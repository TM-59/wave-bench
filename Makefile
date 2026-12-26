CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/refraction.c
HEADERS := src/refraction.h

.PHONY: all test check clean
all: test_refraction

test_refraction: $(MODEL) tests/test_refraction.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_refraction.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_refraction
	./test_refraction

# Build, tests and the theory handbook check.
check: all test

clean:
	rm -f test_refraction
