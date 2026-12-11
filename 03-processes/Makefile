# Chapter Makefile (works with the old GNU make 3.81 that ships with macOS)
#
#   make                          build every example into build/
#   make run                      run every example
#   make run EX=name ARGS="..."   run one example, e.g. make run EX=02_pager ARGS="lru 3 ABCB"
#   make check                    test YOUR code in exercises/ (each test links every exercises/*.c)
#   make check-solutions          test the worked solutions in solutions/
#   make clean                    delete build/

CC     = cc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Iinclude -Itests
LDLIBS = -pthread
SRC    = exercises

EXAMPLES = $(basename $(notdir $(wildcard examples/*.c)))
BINS     = $(addprefix build/,$(EXAMPLES))
TESTS    = $(basename $(notdir $(wildcard tests/test_*.c)))

.PHONY: all run check check-solutions clean

all: $(BINS)

build/%: examples/%.c ; @mkdir -p build && $(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

run: all ; @if [ -n "$(EX)" ]; then ./build/$(EX) $(ARGS); else for b in $(BINS); do echo "== $$b =="; ./$$b < /dev/null; echo; done; fi

check: ; @mkdir -p build; fail=0; for t in $(TESTS); do if $(CC) $(CFLAGS) -o build/$$t tests/$$t.c $(wildcard $(SRC)/*.c) $(LDLIBS); then ./build/$$t || fail=1; else echo "[FAIL] $$t: your code does not compile yet (see the errors above)"; fail=1; fi; done; exit $$fail

check-solutions: ; @$(MAKE) --no-print-directory check SRC=solutions

clean: ; rm -rf build
