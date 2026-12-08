# Top-level Makefile: runs each chapter's Makefile in turn.
# Usage: make | make check | make clean

CHAPTERS = $(wildcard [0-9][0-9]-*)

.PHONY: all check clean

all: ; @for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then $(MAKE) -C $$d || exit 1; fi; done

check: ; @for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then $(MAKE) -C $$d check || exit 1; fi; done

clean: ; @for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then $(MAKE) -C $$d clean; fi; done
