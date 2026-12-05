#include "Board/Board.h"
#include "Common/utility.h"
#include "Common/Exceptions.h"

#include <iostream>
#include <cstdlib>

int main() {
    try {
        Board board;
        util::printVertices(board.getVertices());
        board.printVertices();
        board.printEdges();

    }
    catch (const katan::exceptions::BoardGenerationError& e) {
        std::cerr << "Board generation failed: "
            << e.what() << '\n';

        return EXIT_FAILURE;
    }
    catch (const std::exception& e) {
        std::cerr << "Unexpected error: "
            << e.what() << '\n';

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}