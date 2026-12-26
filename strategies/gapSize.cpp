#include "gapSize.hpp"
#include <unordered_set>

namespace GapSizeStrategy
{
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

    uint8_t getNumBorderingSlots(
        Board &board,
        Coord piece,
        std::unordered_set<uint64_t> &visited,
        bool findEmpty = true)
    {
        if (!inBounds(board, piece) ||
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

    bool isPossibleConfig(Board &board, std::vector<Piece> &remaining_pieces)
    {
        size_t smallestPiece = 100;
        for (auto piece : remaining_pieces)
        {
            size_t pieceSize = getShape(piece).size();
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

    bool dfs(Board &board, std::vector<Piece> remaining_pieces)
    {
        if (remaining_pieces.size() == 0)
        {
            return true;
        }
        if (!isPossibleConfig(board, remaining_pieces))
        {
            return false;
        }
#ifdef VISUALIZE_SEARCH
        eraseBoard();
        std::cout << "\n";
        printBoard(board);
#endif
        Piece piece = remaining_pieces[remaining_pieces.size() - 1];
        std::vector<Coord> &shape = getShape(piece);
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
                        Board boardCopy = {};
                        copyBoard(board, boardCopy);
                        if (fits(boardCopy, permutation))
                        {
                            place(boardCopy, permutation, piece);
                            bool success = dfs(boardCopy, remaining_pieces);
                            if (success)
                            {
                                copyBoard(boardCopy, board);
                                return true;
                            }
                        }
                    }
                }
            }
        }
        return false;
    }

    void run(Board &board)
    {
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
    }
}
