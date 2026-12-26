all: run

run: build
	./out/fit-pieces

build:
	mkdir -p out
	g++ main.cpp shared.cpp strategies/gapSize.cpp strategies/shape.cpp -o out/fit-pieces
