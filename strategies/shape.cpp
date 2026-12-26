#include "shape.hpp"
#include <unordered_set>
#include <algorithm>

namespace ShapeStrategy
{
    struct ShapeData
    {
        Piece piece;
        std::vector<std::vector<Coord>> orientations;
    };

    std::vector<ShapeData> shapeOrientations = {};

    std::vector<Coord> normalizeShape(std::vector<Coord> &shape)
    {
        std::vector<Coord> normalized = {};
        Coord topLeftCoord = shape[0];
        for (auto coord : shape)
        {
            if (coord.y < topLeftCoord.y)
            {
                topLeftCoord.y = coord.y;
            }
            if (coord.x < topLeftCoord.x)
            {
                topLeftCoord.x = coord.x;
            }
        }
        for (auto coord : shape)
        {
            Coord updatedCoord = {static_cast<int8_t>(coord.x - topLeftCoord.x), static_cast<int8_t>(coord.y - topLeftCoord.y)};
            normalized.push_back(updatedCoord);
        }
        std::sort(normalized.begin(), normalized.end(), [](Coord a, Coord b)
                  { return getHash(a) < getHash(b); });

        return normalized;
    }

    bool shapeEqual(std::vector<Coord> &a, std::vector<Coord> &b)
    {
        if (a.size() != b.size())
        {
            return false;
        }
        for (size_t i = 0; i < a.size(); i++)
        {
            if (a[i].x != b[i].x || a[i].y != b[i].y)
            {
                return false;
            }
        }
        return true;
    }

    std::vector<std::vector<Coord>> deduplicateOrientations(std::vector<std::vector<Coord>> &orientations)
    {
        std::vector<std::vector<Coord>> deduplicated = {};
        for (auto &orientation : orientations)
        {
            std::vector<Coord> normalizedOrientation = normalizeShape(orientation);
            bool shapeExists = false;
            for (auto &deduplicatedShape : deduplicated)
            {
                if (shapeEqual(normalizedOrientation, deduplicatedShape))
                {
                    shapeExists = true;
                    break;
                }
            }
            if (!shapeExists)
            {
                deduplicated.push_back(normalizedOrientation);
            }
        }
        return deduplicated;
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

    void createShapeOrientations()
    {
        std::vector<ShapeData> allOrientations = {};
        for (size_t i = 0; i < colorData.size(); i++)
        {
            if (i == Piece::Empty)
            {
                continue;
            }
            std::vector<std::vector<Coord>> positionPermutations = {};
            auto &shape = colorData[i].shape;
            for (uint8_t r = 0; r < 4; r++)
            {
                for (uint8_t f = 0; f < 2; f++)
                {
                    std::vector<Coord> permutation = getPermutation(shape, 0, 0, r, f);
                    positionPermutations.push_back(permutation);
                }
            }
            std::vector<std::vector<Coord>> deduplicatedOrientations = deduplicateOrientations(positionPermutations);
            ShapeData shapeData = {static_cast<Piece>(i), deduplicatedOrientations};
            allOrientations.push_back(shapeData);
        }
        shapeOrientations = allOrientations;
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
                if (numBordering > 0)
                {
                    if (numBordering < smallestPiece)
                    {
                        return false;
                    }
                    for (auto piece : remaining_pieces)
                    {
                        auto &shape = getShape(piece);
                        if (fits(board, shape))
                        {
                            break;
                        }
                        return false;
                    }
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
#ifdef VISUALIZE_SEARCH
        eraseBoard();
        printBoard(board);
#endif
        if (!isPossibleConfig(board, remaining_pieces))
        {
            return false;
        }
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

        createShapeOrientations();
        // dfs(board, allPieces);
        for (const auto &orientation : shapeOrientations)
        {
            std::cout << "Piece: " << (int)orientation.piece << std::endl;
            for (auto shape : orientation.orientations)
            {
                while (!fits(board, shape))
                {
                    for (auto &coord : shape)
                    {
                        coord.x++;
                        coord.y++;
                    }
                }

                Board boardCopy;
                copyBoard(board, boardCopy);
                place(boardCopy, shape, orientation.piece);
                printBoard(boardCopy);
                std::cout << "[ ";
                for (auto coord : shape)
                {
                    std::cout << "(" << (int)coord.x << ", " << (int)coord.y << ") ";
                }
                std::cout << "]\n"
                          << std::endl;
            }
            std::cout << std::endl;
        }
    }
}
