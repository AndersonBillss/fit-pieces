#include <iostream>
#include <cstdint>
#include <vector>
#include <unordered_set>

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

void printBoard(Piece board[BOARD_WIDTH][BOARD_HEIGHT])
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

void initializeBoard(Piece board[BOARD_WIDTH][BOARD_HEIGHT])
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

std::vector<Coord> getPermutation(std::vector<Coord> &coords, uint8_t x, uint8_t y, uint8_t r, uint8_t f)
{
    std::vector<Coord> result = {};
    for (const auto coord : coords)
    {
        Coord flipped = flipX(coord, f);
        Coord rotated = rotateCw(flipped, r);
        Coord translated = {static_cast<int8_t>(x + rotated.x), static_cast<int8_t>(y + rotated.y)};
        result.push_back(translated);
    }
    return result;
}

bool fits(Piece board[BOARD_WIDTH][BOARD_HEIGHT], std::vector<Coord> permutation)
{
    for (const auto coord : permutation)
    {
        if (coord.x >= BOARD_WIDTH ||
            coord.x < 0 ||
            coord.y >= BOARD_HEIGHT ||
            coord.y < 0 ||
            board[coord.x][coord.y] != Piece::Empty)
        {
            return false;
        }
    }
    return true;
}

void place(Piece board[BOARD_WIDTH][BOARD_HEIGHT], std::vector<Coord> &piece, Piece color)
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

uint8_t getNumBorderingSlots(
    Piece board[BOARD_WIDTH][BOARD_HEIGHT],
    Coord piece,
    std::unordered_set<uint64_t> &visited,
    bool findEmpty = true)
{
    if (piece.x >= BOARD_WIDTH ||
        piece.x < 0 ||
        piece.y >= BOARD_HEIGHT ||
        piece.y < 0 ||
        (board[piece.x][piece.y] != Piece::Empty) == findEmpty ||
        visited.find(getHash(piece)) != visited.end())
    {
        return 0;
    }
    visited.emplace(getHash(piece));
    uint8_t numBorderingRight = getNumBorderingSlots(board, {static_cast<int8_t>(piece.x + 1), piece.y}, visited);
    uint8_t numBorderingLeft = getNumBorderingSlots(board, {static_cast<int8_t>(piece.x - 1), piece.y}, visited);
    uint8_t numBorderingDown = getNumBorderingSlots(board, {piece.x, static_cast<int8_t>(piece.y + 1)}, visited);
    uint8_t numBorderingUp = getNumBorderingSlots(board, {piece.x, static_cast<int8_t>(piece.y - 1)}, visited);
    return 1 + numBorderingRight + numBorderingDown + numBorderingUp + numBorderingLeft;
}

bool isPossibleConfig(Piece board[BOARD_WIDTH][BOARD_HEIGHT], std::vector<Piece> &remaining_pieces)
{
    size_t smallestPiece = 100;
    for (auto piece : remaining_pieces)
    {
        size_t pieceSize = colorData[piece].shape.size();
        if (pieceSize < smallestPiece)
        {
            smallestPiece = pieceSize;
        }
    }

    std::unordered_set<uint64_t> visited = {};
    for (int8_t i = 0; i < BOARD_WIDTH; i++)
    {
        for (int8_t j = 0; j < BOARD_HEIGHT; j++)
        {
            uint8_t numBordering = getNumBorderingSlots(board, {i, j}, visited);
            if (numBordering > 0 && numBordering < smallestPiece)
            {
                return false;
            }
        }
    }
    return true;
}

bool dfs(Piece board[BOARD_WIDTH][BOARD_HEIGHT], std::vector<Piece> remaining_pieces)
{
    if (remaining_pieces.size() == 0)
    {
        return true;
    }
    // eraseBoard();
    // printBoard(board);
    if (!isPossibleConfig(board, remaining_pieces))
    {
        return false;
    }
    Piece piece = remaining_pieces[remaining_pieces.size() - 1];
    std::vector<Coord> &shape = colorData[piece].shape;
    remaining_pieces.pop_back();

    for (uint8_t i = 0; i < BOARD_WIDTH; i++)
    {
        for (uint8_t j = 0; j < BOARD_HEIGHT; j++)
        {
            for (uint8_t r = 0; r < 4; r++)
            {
                for (uint8_t f = 0; f < 2; f++)
                {
                    std::vector<Coord> permutation = getPermutation(shape, i, j, r, f);
                    Piece board_copy[BOARD_WIDTH][BOARD_HEIGHT];
                    copyBoard(board, board_copy);
                    if (fits(board_copy, permutation))
                    {
                        place(board_copy, permutation, piece);
                        bool success = dfs(board_copy, remaining_pieces);
                        if (success)
                        {
                            copyBoard(board_copy, board);
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main(int argc, char **argv)
{
    Piece board[BOARD_WIDTH][BOARD_HEIGHT];
    initializeBoard(board);
    std::vector<Piece> allPieces = {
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
        Gray,
    };
    dfs(board, allPieces);
    printBoard(board);
}
