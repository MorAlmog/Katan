#pragma once

#include <array>
#include "Board/VertexCoordinate.h"

enum class Direction {
    EAST,
    SOUTHEAST,
    SOUTHWEST,
    WEST,
    NORTHWEST,
    NORTHEAST
};

class Coordinate {
private:
    int q;
    int r;

    static constexpr int vertexOffsets[6][2] = {
    { 1, -1}, // Northeast
    { 1,  1}, // Southeast
    { 0,  2}, // South
    {-1,  1}, // Southwest
    {-1, -1}, // Northwest
    { 0, -2}  // North
    };

public:
    constexpr Coordinate(int q, int r) : q(q), r(r) {}
    std::array<VertexCoordinate, 6> calculateVertices() const;
    constexpr Coordinate operator+(const Coordinate& other) const;

    constexpr Coordinate getNeighbor(Direction direction) const;
};