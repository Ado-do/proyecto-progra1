# A simple Makefile for compiling small SDL projects

ifeq ($(OS),Windows_NT) # Windows
# SDL Development include file and directory
SDL_DEVELOPMENT_INC := C:\msys64\mingw64\include\SDL2
SDL_DEVELOPMENT_DIR := C:\msys64\mingw64\lib

CFLAGS := -ggdb3 -O0 --std=c99 -Wall -Wextra
# CFLAGS := -ggdb3 -O0 -mwindows --std=c99 -Wall

# Library Flags
LIBS := -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -lm

# Distribution
DIST_NAME := SDL2-tetris-windows
DIST_DEPENDENCIES := SDL2.dll

RM := del /q /f

else # Linux
# SDL Development include file and directory
SDL_DEVELOPMENT_INC := /usr/include/SDL2

LIBS := $(shell pkg-config --libs sdl2 SDL2_image SDL2_mixer SDL2_ttf) -lm
# SDL_LDFLAGS := $(shell pkg-config --libs sdl2)

CFLAGS := $(shell pkg-config --cflags sdl2 SDL2_image SDL2_mixer SDL2_ttf) -ggdb3 -O0 --std=c99 -Wall -Wextra
# SDL_CFLAGS := $(shell pkg-config --cflags sdl2)

# Distribution
DIST_NAME := SDL2-tetris-linux
DIST_DEPENDENCIES := $(OBJ)

RM := rm -f

endif

# set the compiler
CC := gcc

# add header files here
HDRS := $(wildcard src/*.h)

# add source files here
SRCS := $(wildcard src/*.c)

# generate names of object files
OBJS := $(patsubst src/%.c,build/%.o,$(SRCS))

# name of executable
EXEC := build/tetris.exe

# default recipe
all: $(EXEC) $(SRCS)	

nowindow: CFLAGS+=-mwindows

nowindow: all	

# recipe for building the final executable
$(EXEC): $(OBJS) $(HDRS) makefile
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LIBS)

# recipe for building object files
build/%.o: src/%.c $(HDRS) makefile
	@mkdir -p build
	$(CC) -o $@ $< -c $(CFLAGS)

# recipe to clean the workspace
clean:	
	$(RM) -r build

run: $(EXEC)
	./$(EXEC)

.PHONY: all nowindow clean
