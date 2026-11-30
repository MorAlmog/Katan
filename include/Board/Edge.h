#pragma once

#include "Common\Types.h"

class Edge {
private:
    PlayerID owner = NO_PLAYER;

    VertexID v1;
    VertexID v2;

public:
    Edge(VertexID v1, VertexID v2);

    PlayerID getOwner() const;

    VertexID getV1() const;
    VertexID getV2() const;

    bool isOccupied() const;
};