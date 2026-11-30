#pragma once

#include <compare>

class VertexCoordinate {
private:
    int x;
    int y;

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
};