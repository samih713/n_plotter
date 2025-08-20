###############################################################################
# n_plotter - simple Makefile for raylib based library + demo
###############################################################################

CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
INCLUDES = -Iinclude
LDFLAGS ?= -lm -lraylib -lpthread -ldl -lrt -lX11

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
LIB = libnplotter.a

.PHONY: all clean demo run install

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $@ $^

%.o: %.c include/plotter.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

examples/demo: examples/demo.c $(LIB)
	$(CC) $(CFLAGS) $(INCLUDES) $< -L. -lnplotter $(LDFLAGS) -o $@

demo: examples/demo

run: examples/demo
	./examples/demo

clean:
	rm -f $(OBJ) $(LIB) examples/demo

install: $(LIB)
	@echo "Manual install: cp libnplotter.a include/plotter.h /usr/local/{lib,include}"
