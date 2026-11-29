# Author - Pranava Kumar
SRC_DIR := src
INC_DIR := include
OBJ_DIR := obj

CC := gcc
# sdl2-config gives the right sdl2 flags on windows (msys2) and on linux
CFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -I$(INC_DIR) $(shell sdl2-config --cflags)
# leave out -mwindows so windows keeps the console for our timing output
LIBS := $(filter-out -mwindows,$(shell sdl2-config --libs))

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))
TARGET := pgmview

all: $(TARGET)

# link all the .o files into pgmview
$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(LIBS)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# compiles one .c file into a .o file
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(wildcard $(INC_DIR)/*.h) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TARGET).exe test_files
