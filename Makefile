CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
LDLIBS  += -lm
PYTHON  ?= python3

MODEL   := src/refraction.c
HEADERS := src/refraction.h

.PHONY: all test check clean theory-figs
all: test_refraction theory_figs

test_refraction: $(MODEL) tests/test_refraction.c $(HEADERS) tests/check.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) tests/test_refraction.c $(LDLIBS)

# Unit tests of the models against theory.
test: test_refraction
	./test_refraction

# Build, tests and the theory handbook check.
check: all test

# Regenerates the figures of docs/theory and docs/theory/figures/values.md.
theory_figs: $(MODEL) src/svg.c tests/theory_figs.c $(HEADERS) src/svg.h
	$(CC) $(CFLAGS) -o $@ $(MODEL) src/svg.c tests/theory_figs.c $(LDLIBS)

theory-figs: theory_figs
	mkdir -p docs/theory/figures
	./theory_figs docs/theory/figures

clean:
	rm -f test_refraction theory_figs
