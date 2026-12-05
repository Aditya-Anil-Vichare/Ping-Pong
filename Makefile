all:
	gcc -Isrc/include -Lsrc/lib -o ping_pong main.c -lSDL3 -lm -lSDL3_image
