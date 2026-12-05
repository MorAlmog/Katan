#pragma once

#include <array>
#include "Board/VertexCoordinate.h"
#include "Common/Types.h"

enum class Direction {
    EAST,
    SOUTHEAST,
    SOUTHWEST,
    WEST,
    NORTHWEST,
    NORTHEAST
};

class HexCoordinate {
private:
    int q;
    int r;

    // Vertex's coordinates of each hexagon, calculated by
    // V_i=(2q+r+dx,3r+dy)
    static constexpr int vertexOffsets[6][2] = {
    { 1, -1}, // Northeast
    { 1,  1}, // Southeast
    { 0,  2}, // South
    {-1,  1}, // Southwest
    {-1, -1}, // Northwest
    { 0, -2}  // North
    };

    // Edge coordinates represent twice the edge midpoint.
    // E = V1 + V2
    // E_i = (4q + 2r + dx, 6r + dy)
    static constexpr int edgeOffsets[6][2] = {
    { 2,  0}, // East
    { 1,  3}, // Southeast
    {-1,  3}, // Southwest
    {-2,  0}, // West
    {-1, -3}, // Northwest
    { 1, -3}  // Northeast
    };

public:
    constexpr HexCoordinate(int q, int r) : q(q), r(r) {}
    std::array<VertexCoordinate, 6> calculateVertices() const;
    HexCoordinate operator+(const HexCoordinate& other) const;

    std::array<EdgeCoordinate, 6> calculateEdges() const;
    HexCoordinate getNeighbour(Direction direction) const;

    int getQ() const {
        return q;
    }
    int getR() const {
        return r;
    }
};