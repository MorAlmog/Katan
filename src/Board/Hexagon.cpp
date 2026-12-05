#include "Board/Hexagon.h"

Hexagon::Hexagon(
    HexCoordinate coordinate,
    const std::array<VertexID, 6>& vertexIDs,
    const std::array<EdgeID, 6>& edgeIDs
) :
    coordinate(coordinate),
    vertexIDs(vertexIDs),
    edgeIDs(edgeIDs) {}

// ----------- getters -----------
HexCoordinate Hexagon::getCoordinate() const {
    return coordinate;
}

Resource Hexagon::getResource() const {
    return resource;
}

int Hexagon::getNumber() const {
    return number;
}

VertexID Hexagon::getVertexID(int index) const {
    return vertexIDs.at(index);
}

EdgeID Hexagon::getEdgeID(int index) const {
    return edgeIDs.at(index);
}

// ----------- setters -----------
void Hexagon::setResource(Resource resource) {
    this->resource = resource;
}

void Hexagon::setNumber(int number) {
    this->number = number;
}