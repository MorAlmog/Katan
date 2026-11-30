#pragma once

#include "Board\Edge.h"

Edge::Edge(VertexID v1, VertexID v2)
    : v1(v1), v2(v2) {}

PlayerID Edge::getOwner() const {
    return owner;
}

VertexID Edge::getV1() const {
    return v1;
}

VertexID Edge::getV2() const {
    return v2;
}

bool Edge::isOccupied() const {
    return owner != NO_PLAYER;
}