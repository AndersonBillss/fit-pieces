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

std::vector<ColorData> colorData = {
    {
        // Empty
        {{}},
        "40",
    },
    {
        // Red
        {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}},
        "41",
    },
    {
        // Orange
        {{0, 0}, {1, 0}, {2, 0}, {0, 1}},
        "48;5;208",
    },
    {
        // Yellow
        {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {2, 1}},
        "43",
    },
    {
        // Lime
        {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
        "48;5;118",
    },
    {
        // Green
        {{1, 0}, {2, 0}, {3, 0}, {0, 1}, {1, 1}},
        "42",
    },
    {
        // LightBlue
        {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {0, 2}},
        "46",
    },
    {
        // Blue
        {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {0, 1}},
        "44",
    },
    {
        // Purple
        {{0, 0}, {1, 0}, {2, 0}, {3, 0}},
        "48;5;129",
    },
    {
        // Magenta
        {{1, 0}, {2, 0}, {0, 1}, {1, 1}, {0, 2}},
        "45",
    },
    {
        // Pink
        {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {1, 1}},
        "48;5;213",
    },
    {
        // White
        {{0, 0}, {1, 0}, {0, 1}},
        "47",
    },
    {
        // Gray
        {{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}},
        "48;5;245",
    },
};

std::vector<Coord> &getShape(Piece piece)
{
    return colorData[piece].shape;
}

void printBoard(Board &board)
{
    std::string boardStr = "";
    for (uint16_t j = 0; j < BOARD_HEIGHT; j++)
    {
        for (uint16_t i = 0; i < BOARD_WIDTH; i++)
        {
            ColorData &pieceData = colorData[board[i][j]];
            boardStr += "\033[" + pieceData.colorCode + "m  \033[0m";
        }
        boardStr += "\n";
    }
    std::cout << boardStr << std::endl;
}

void eraseBoard()
{
    std::cout << "\033[2J\033[H";
}

Coord flipX(Coord coord, uint8_t config = 0)
{
    return {coord.x, config == 1 ? coord.y : static_cast<int8_t>(-coord.y)};
}

Coord rotateCw(Coord coord, uint8_t config = 0)
{
    Coord result = coord;
    for (uint8_t i = 0; i < config; i++)
    {
        result = {coord.y, static_cast<int8_t>(-coord.x)};
    }
    return result;
}

void initializeBoard(Board &board)
{
    for (uint16_t i = 0; i < BOARD_WIDTH; i++)
    {
        for (uint16_t j = 0; j < BOARD_HEIGHT; j++)
        {
            board[i][j] = Empty;
        }
    }
}

void copyBoard(Piece source[BOARD_WIDTH][BOARD_HEIGHT], Piece target[BOARD_WIDTH][BOARD_HEIGHT])
{
    for (uint8_t i = 0; i < BOARD_WIDTH; i++)
    {
        for (uint8_t j = 0; j < BOARD_HEIGHT; j++)
        {
            target[i][j] = source[i][j];
        }
    }
}

bool inBounds(Board &board, Coord coord)
{
    return coord.x < BOARD_WIDTH &&
           coord.x >= 0 &&
           coord.y < BOARD_HEIGHT &&
           coord.y >= 0;
}

bool fits(Board &board, std::vector<Coord> piece)
{
    for (const auto coord : piece)
    {
        if (!inBounds(board, coord) || board[coord.x][coord.y] != Piece::Empty)
        {
            return false;
        }
    }
    return true;
}

void place(Board &board, std::vector<Coord> &piece, Piece color)
{
    for (auto coord : piece)
    {
        board[coord.x][coord.y] = color;
    }
}

uint64_t getHash(Coord piece)
{
    return (piece.x << 8) | piece.y;
}
