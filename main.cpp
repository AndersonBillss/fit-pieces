#include "shared.hpp"
#include "strategies/gapSize.hpp"

int main(int argc, char **argv)
{
    Board board = {};
    gapSizeStrategy(board);
    printBoard(board);
}
