CC = gcc
CFLAGS = -Wall -Wextra -O2 -lX11

bin/exe: obj/main.o obj/run.o obj/window.o
	$(CC) $(CFLAGS) $^ -o bin/exe

obj/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf bin/* obj/*
