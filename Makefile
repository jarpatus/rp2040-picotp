CC = gcc
CFLAGS = -Wall -Wextra -std=c11

picotp: main.c secret.c platform_terminal.c
	$(CC) $(CFLAGS) -o $@ $^

firmware:
	mkdir -p build
	cd build && cmake .. && $(MAKE)

clean:
	rm -f picotp
	rm -rf build
