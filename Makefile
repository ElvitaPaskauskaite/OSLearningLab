# Top-level Makefile: runs each chapter's Makefile in turn.
#   make                   build every chapter's examples
#   make check             test YOUR exercises in every chapter
#   make check-solutions   test the worked solutions (what CI runs)
#   make clean             delete every build/ folder

CHAPTERS = $(wildcard [0-9][0-9]-*)

.PHONY: all check check-solutions clean

all: ; @for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then $(MAKE) -s --no-print-directory -C $$d || exit 1; fi; done

check: ; @fail=0; for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then echo "== $$d"; $(MAKE) -s --no-print-directory -C $$d check || fail=1; fi; done; exit $$fail

check-solutions: ; @fail=0; for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then echo "== $$d"; $(MAKE) -s --no-print-directory -C $$d check-solutions || fail=1; fi; done; exit $$fail

clean: ; @for d in $(CHAPTERS); do if [ -f $$d/Makefile ]; then $(MAKE) -s --no-print-directory -C $$d clean; fi; done
