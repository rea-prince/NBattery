CC := gcc
FLAGS := -std=c99 -Wall
LINKS := -lkernel32 -lshell32 -luser32
INCLUDE := -Iinclude
NAME := NBattery
OUT := build

SRC := $(wildcard src/*.c)
RSC := $(wildcard src/*.rc)

RES := $(OUT)/res.res

.PHONY: all clean

all:
	mkdir -p build
	windres $(RSC) -O coff -o $(RES)
	$(CC) $(FLAGS) $(INCLUDE) $(SRC) $(RES) $(LINKS) -o $(OUT)/$(NAME).exe

clean:
	rm -rf build
