# Compiler and flags
CC = gcc
CFLAGS = -Wall -Werror -std=c99 -O2

# Source files
SRC_DIR = src
SOURCES = $(SRC_DIR)/assg.c $(SRC_DIR)/vector.c $(SRC_DIR)/spheres.c $(SRC_DIR)/color.c

# Object files
OBJS = assg.o vector.o spheres.o color.o

# Targets
all: MS1 MS2 FS

# MS1 target
MS1: assg1.o vector.o spheres.o color.o
	$(CC) $(CFLAGS) -DMS1 assg.o vector.o spheres.o color.o -o MS1_assg -lm

# MS2 target
MS2: assg2.o vector.o spheres.o color.o
	$(CC) $(CFLAGS) -DMS2 assg.o vector.o spheres.o color.o -o MS2_assg -lm

# FS target
FS: assg3.o vector.o spheres.o color.o
	$(CC) $(CFLAGS) -DFS assg.o vector.o spheres.o color.o -o FS_assg -lm

# Compile individual object files
assg1.o: $(SRC_DIR)/assg.c $(SRC_DIR)/vector.h $(SRC_DIR)/spheres.h $(SRC_DIR)/color.h
	$(CC) $(CFLAGS) -DMS1 -c $(SRC_DIR)/assg.c -o assg.o -lm

assg2.o: $(SRC_DIR)/assg.c $(SRC_DIR)/vector.h $(SRC_DIR)/spheres.h $(SRC_DIR)/color.h
	$(CC) $(CFLAGS) -DMS2 -c $(SRC_DIR)/assg.c -o assg.o -lm

assg3.o: $(SRC_DIR)/assg.c $(SRC_DIR)/vector.h $(SRC_DIR)/spheres.h $(SRC_DIR)/color.h
	$(CC) $(CFLAGS) -DFS -c $(SRC_DIR)/assg.c -o assg.o -lm

vector.o: $(SRC_DIR)/vector.c $(SRC_DIR)/vector.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/vector.c -o vector.o -lm

spheres.o: $(SRC_DIR)/spheres.c $(SRC_DIR)/spheres.h $(SRC_DIR)/vector.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/spheres.c -o spheres.o -lm

color.o: $(SRC_DIR)/color.c $(SRC_DIR)/color.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/color.c -o color.o -lm

# Clean target to remove all generated files
clean:
	rm -f *.o MS1_assg MS2_assg FS_assg