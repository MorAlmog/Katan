#include "Board/HexCoordinate.h"
#include <stdexcept>

HexCoordinate HexCoordinate::operator+(const HexCoordinate& other) const {
    return {
        q + other.q,
        r + other.r
    };
};

std::array<VertexCoordinate, 6>
HexCoordinate::calculateVertices() const {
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

std::array<EdgeCoordinate, 6> HexCoordinate::calculateEdges() const {
    // v1 + v2 = 2 * edge midpoint
    int x = 4 * q + 2 * r;
    int y = 6 * r;

    std::array<EdgeCoordinate, 6> result;

    for (int i = 0; i < 6; i++) {
        result[i] = EdgeCoordinate(
            x + edgeOffsets[i][0],
            y + edgeOffsets[i][1]
        );
    }
    return result;
}

// N(v) = { v + d : d in D }
HexCoordinate HexCoordinate::getNeighbour(Direction direction) const {
    switch (direction) {
    case Direction::EAST:
        return *this + HexCoordinate(1, 0);

    case Direction::SOUTHEAST:
        return *this + HexCoordinate(0, 1);

    case Direction::SOUTHWEST:
        return *this + HexCoordinate(-1, 1);

    case Direction::WEST:
        return *this + HexCoordinate(-1, 0);

    case Direction::NORTHWEST:
        return *this + HexCoordinate(0, -1);

    case Direction::NORTHEAST:
        return *this + HexCoordinate(1, -1);
    }

    throw std::invalid_argument("Invalid direction");
}