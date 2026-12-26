#include "shared.hpp"
#include "strategies/gapSize.hpp"
#include "strategies/deduplicatedGapSize.hpp"

int main(int argc, char **argv)
{
    Board board = {};
    GapSizeStrategy::run(board);
    std::cout << "Final result:" << std::endl;
    printBoard(board);
}
