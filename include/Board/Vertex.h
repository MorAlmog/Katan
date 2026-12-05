#pragma once

#include "Common/Types.h"
#include "Board/BuildingType.h"
#include "Board/VertexCoordinate.h"

#include <vector>

// idea - Vertex& vertex = vertices.at(vertexMap.at(vc));

class Vertex {
private:
    VertexCoordinate coordinate;
    const VertexID id;
    PlayerID owner = NO_PLAYER;

    BuildingType building = BuildingType::NONE;
    std::vector<EdgeID> edges;

    friend class Board;

    void connectEdge(EdgeID edge);

public:
    Vertex(int x, int y, VertexID id);
    Vertex(const VertexCoordinate& vc, VertexID id);

    PlayerID getOwner() const;
    BuildingType getBuilding() const;
    const std::vector<EdgeID>& getEdgeIDs() const;

    void print() const;

    int getX() const {
        return coordinate.getX();
    }
    int getY() const {
        return coordinate.getY();
    }
    VertexID getID() const {
        return id;
    }
    VertexCoordinate getCoordinates() const {
        return coordinate;
    }

    bool isOccupied() const;

private:

};