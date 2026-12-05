#include "Board/Vertex.h"
#include <iostream>

Vertex::Vertex(int x, int y, VertexID id)
    : coordinate(VertexCoordinate(x,y)), id(id) { }

Vertex::Vertex(const VertexCoordinate& coordinate, VertexID id) 
    : coordinate(coordinate), id(id) {
}

PlayerID Vertex::getOwner() const {
    return owner;
}

BuildingType Vertex::getBuilding() const {
    return building;
}

const std::vector<EdgeID>& Vertex::getEdgeIDs() const {
    return edges;
}

void Vertex::print() const {
    std::cout << "Vertex " << id << ": (" << coordinate.getX() << "," << coordinate.getY() << ")\n";
}

bool Vertex::isOccupied() const {
    return building != BuildingType::NONE;
}

void Vertex::connectEdge(EdgeID edge) {
    edges.push_back(edge);
}