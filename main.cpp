#include "shared.hpp"
#include "strategies/gapSize.hpp"
#include "strategies/shape.hpp"

int main(int argc, char **argv)
{
    Board board = {};
    ShapeStrategy::run(board);
    std::cout << "Final result" << std::endl;
    printBoard(board);
}
