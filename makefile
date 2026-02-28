CC = g++
CFLAGS = -Wall -std=c++20 -lglfw
INCLUDE = ./include/
GLAD = ./lib/glad/glad.c
SRC = ./src/pong.cpp
OUT = ./build/

all: pong

pong: $(GLAD) $(INCLUDE) $(SRC)
	$(CC) $(CFLAGS) -o $(OUT)$@ $(SRC) $(GLAD) -I $(INCLUDE)

clean:
	rm -rf $(OUT)*
