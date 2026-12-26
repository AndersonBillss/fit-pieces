all: run

run: build
	./out/fit-pieces

build:
	mkdir -p out
	g++ main.cpp shared.cpp strategies/gapSize.cpp strategies/deduplicatedGapSize.cpp -o out/fit-pieces
