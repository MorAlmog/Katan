#include "Board\Hexagon.h"

#include "Board/Hexagon.h"

Hexagon::Hexagon(
    Coordinate coordinate,
    const std::array<VertexID, 6>& verticesID,
    const std::array<EdgeID, 6>& edgesID
) :
    coordinate(coordinate),
    verticesID(verticesID),
    edgesID(edgesID) {}

// ----------- getters -----------
Coordinate Hexagon::getCoordinate() const {
    return coordinate;
}

Resource Hexagon::getResource() const {
    return resource;
}

int Hexagon::getNumber() const {
    return number;
}

VertexID Hexagon::getVertex(int index) const {
    return verticesID.at(index);
}

EdgeID Hexagon::getEdge(int index) const {
    return edgesID.at(index);
}

// ----------- setters -----------
void Hexagon::setResource(Resource resource) {
    this->resource = resource;
}

void Hexagon::setNumber(int number) {
    this->number = number;
}