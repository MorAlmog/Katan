#include "Board/VertexCoordinate.h"
#include <array>

// calculates *potential* neighbours, Board responsible for confirmation
std::array<VertexCoordinate, 3> VertexCoordinate::calculateNeighbours() const{
    // different offsets for type A and type B vertices (bipartite graph)
    int direction = isTypeA() ? 1 : -1;
    std::array<VertexCoordinate, 3> neighbours;

    for (int i = 0; i < 3; i++) {
        neighbours[i] = VertexCoordinate(
            x + neighbourOffsets[i][0],
            y + direction * neighbourOffsets[i][1]
        );
    }
    return neighbours;
}