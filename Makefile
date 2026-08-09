CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRC = source/main.c source/app.c source/animation.c
OUT = build/hotcup

all: $(OUT)

$(OUT): $(SRC)
	mkdir -p build
	$(CC) $(SRC) $(CFLAGS) -o $(OUT)

run: $(OUT)
	./$(OUT)

clean:
	rm -rf build/*
