# Build the OSLearningLab server.
#   make         build build/oslab-server
#   make run     build it, then start it
#   make clean   delete the build folder
CC     = cc
CFLAGS = -Wall -Wextra -std=gnu11 -g
LDLIBS = -pthread
SRC    = $(wildcard src/*.c)
BIN    = build/oslab-server

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) ; @mkdir -p build && $(CC) $(CFLAGS) $(SRC) -o $@ $(LDLIBS)

run: $(BIN) ; ./$(BIN)

clean: ; rm -rf build
