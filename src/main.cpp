#include <iostream>

#include "Board/Board.h"
#include "Common/utility.h"

int main() {
    std::cout << _MSVC_LANG << std::endl;
    Board board;
    util::printVertices(board.getVertices());
    
}