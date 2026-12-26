#include "shared.hpp"
#include "strategies/gapSize.hpp"
#include "strategies/deduplicatedGapSize.hpp"

int main(int argc, char **argv)
{
    Board board = {};
    DeduplicatedGapSizeStrategy::run(board);
    std::cout << "Final result:" << std::endl;
    printBoard(board);
}
