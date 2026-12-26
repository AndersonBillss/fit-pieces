all: run

run: build
	./out/fit-pieces

build:
	mkdir -p out
	g++ main.cpp -o out/fit-pieces