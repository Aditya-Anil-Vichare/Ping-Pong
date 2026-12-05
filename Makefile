all:
	gcc -Isrc/include -Lsrc/lib -o chess main.c -lSDL3 -lm -lSDL3_image
