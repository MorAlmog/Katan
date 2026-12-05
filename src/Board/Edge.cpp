#include "Board/Edge.h"
#include "Board/Vertex.h"
#include <iostream>
#include <vector>

Edge::Edge(VertexID v1, VertexID v2, EdgeID id)
    : id(id), vertexIDs{ v1, v2 } {}

PlayerID Edge::getOwner() const {
    return owner;
}

VertexID Edge::getV1() const {
    return vertexIDs[0];
}

VertexID Edge::getV2() const {
    return vertexIDs[1];
}

EdgeID Edge::getID() const {
    return id;
}

bool Edge::isOccupied() const {
    return owner != NO_PLAYER;
}

void Edge::print(const std::vector<Vertex>& vertices) const {
    const auto& c1 = vertices.at(vertexIDs[0]).getCoordinates();
    const auto& c2 = vertices.at(vertexIDs[1]).getCoordinates();

    std::cout << "E" << id << ": " 
        << "v" << vertexIDs[0]
        << " (" << c1.getX() << ", " << c1.getY() << ")"
        << " -- "
        << "v" << vertexIDs[1]
        << " (" << c2.getX() << ", " << c2.getY() << ")"
        << '\n';
}