#pragma once
#include <utility>

using PlayerID = int;
using VertexID = int;
using EdgeID = int;
using HexagonID = int;
using EdgeCoordinate = std::pair<int, int>;

inline constexpr PlayerID NO_PLAYER = -1;
inline constexpr VertexID INVALID_VERTEX = -1;
inline constexpr EdgeID INVALID_EDGE = -1;
inline constexpr HexagonID INVALID_HEXAGON = -1;
