#include "Board/Coordinate.h"

constexpr Coordinate Coordinate::operator+(const Coordinate& other) const {
    return {
        q + other.q,
        r + other.r
    };
};

//std::array<VertexCoordinate, 6>
//Coordinate::calculateVertices() const {
//    int x = 2 * q + r;
//    int y = 3 * r;
//
//    return {
//        VertexCoordinate(x + 1, y - 1),
//        VertexCoordinate(x + 1, y + 1),
//        VertexCoordinate(x,     y + 2),
//        VertexCoordinate(x - 1, y + 1),
//        VertexCoordinate(x - 1, y - 1),
//        VertexCoordinate(x,     y - 2)
//    };
//}

std::array<VertexCoordinate, 6>
Coordinate::calculateVertices() const {
    int x = 2 * q + r;
    int y = 3 * r;

    std::array<VertexCoordinate, 6> result;

    for (int i = 0; i < 6; i++) {
        result[i] = VertexCoordinate(
            x + vertexOffsets[i][0],
            y + vertexOffsets[i][1]
        );
    }

    return result;
}

// N(v) = { v + d : d in D }
constexpr Coordinate Coordinate::getNeighbor(Direction direction) const {
    switch (direction) {
    case Direction::EAST:
        return *this + Coordinate(1, 0);

    case Direction::SOUTHEAST:
        return *this + Coordinate(0, 1);

    case Direction::SOUTHWEST:
        return *this + Coordinate(-1, 1);

    case Direction::WEST:
        return *this + Coordinate(-1, 0);

    case Direction::NORTHWEST:
        return *this + Coordinate(0, -1);

    case Direction::NORTHEAST:
        return *this + Coordinate(1, -1);
    }

    throw "Invalid direction";
}