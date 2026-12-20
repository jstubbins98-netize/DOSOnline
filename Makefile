CC = gcc
FLAGS = -m16 -march=i386 -Os -ffreestanding -fno-pie -fno-stack-protector -fno-asynchronous-unwind-tables -Wall -Wextra
SRC = src/start.S src/main.c src/pc.c src/internet.c src/term.c
all: build/ONLINE.COM
build:
	mkdir -p build
build/ONLINE.COM: $(SRC) $(wildcard src/*.h) com.ld | build
	$(CC) $(FLAGS) -nostdlib -static -no-pie -Wl,--build-id=none,-T,com.ld,-Map,build/online.map -o $@ $(SRC)
check: all
	$(CC) tests/test_term.c src/term.c -o build/term && build/term
	$(CC) tests/test_internet.c src/internet.c -o build/internet && build/internet
	$(CC) tests/test_wifi.c -o build/wifi && build/wifi
clean:
	rm -rf build
.PHONY: all check clean

dist: all
	python3 package.py
.PHONY: dist
