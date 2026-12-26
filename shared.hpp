#define VISUALIZE_SEARCH

#pragma once
#include <iostream>
#include <cstdint>
#include <vector>

enum Piece : uint8_t
{
    Empty,
    Red,
    Orange,
    Yellow,
    Lime,
    Green,
    LightBlue,
    Blue,
    Purple,
    Magenta,
    Pink,
    White,
    Gray
};

struct Coord
{
    int8_t x;
    int8_t y;
};

struct ColorData
{
    std::vector<Coord> shape;
    std::string colorCode;
};

#define BOARD_WIDTH 11
#define BOARD_HEIGHT 5

using Board = Piece[BOARD_WIDTH][BOARD_HEIGHT];

extern std::vector<ColorData> colorData;

std::vector<Coord> &getShape(Piece piece);

void printBoard(Board &board);

void eraseBoard();

Coord flipX(Coord coord, uint8_t config = 0);

Coord rotateCw(Coord coord, uint8_t config = 0);

void initializeBoard(Board &board);

void copyBoard(Piece source[BOARD_WIDTH][BOARD_HEIGHT], Piece target[BOARD_WIDTH][BOARD_HEIGHT]);

bool inBounds(Board &board, Coord coord);

bool fits(Board &board, std::vector<Coord> piece);

void place(Board &board, const std::vector<Coord> &piece, Piece color);

uint64_t getHash(Coord piece);
