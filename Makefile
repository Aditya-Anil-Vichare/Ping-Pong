all:
	gcc -Isrc/include -Lsrc/lib -o main main.c -lSDL3 -lm