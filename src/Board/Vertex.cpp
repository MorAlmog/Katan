#include "Board\Vertex.h"

Vertex::Vertex(int x, int y)
    : x(x), y(y) {}

Vertex::Vertex(const VertexCoordinate& vc)
    : Vertex(vc.getX(), vc.getY()) {}

PlayerID Vertex::getOwner() const {
    return owner;
}

BuildingType Vertex::getBuilding() const {
    return building;
}

const std::vector<EdgeID>& Vertex::getEdges() const {
    return edges;
}

bool Vertex::isOccupied() const {
    return building != BuildingType::NONE;
}

void Vertex::connectEdge(EdgeID edge) {
    edges.push_back(edge);
}