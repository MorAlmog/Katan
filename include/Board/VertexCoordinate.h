#pragma once

#include <compare>
#include <array>

class VertexCoordinate {
private:
    int x;
    int y;

    static constexpr int neighbourOffsets[3][2] = {
    { 0, -2 },
    {-1,  1 },
    { 1,  1 }
    };

public:
    constexpr VertexCoordinate(int x = 0, int y = 0) 
        : x(x), y(y) {}

    constexpr int getX() const {
        return x;
    }

    constexpr int getY() const {
        return y;
    }

    auto operator<=>(const VertexCoordinate& other) const = default;

    bool isTypeA() const {
        return ((y % 3 + 3) % 3 == 1);
    }

    std::array<VertexCoordinate, 3> calculateNeighbours() const;
};