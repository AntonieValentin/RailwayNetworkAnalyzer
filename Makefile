CFLAGS=-Wall -Werror

build:	functii.c main.c
	gcc functii.c main.c $(CFLAGS) -o tema3
clean:
	rm -f main tema3
