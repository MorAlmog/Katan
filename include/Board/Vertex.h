#pragma once

#include "Common/Types.h"
#include "Board/BuildingType.h"
#include "Board/VertexCoordinate.h"

#include <vector>

class Vertex {
private:
    int x = 0;
    int y = 0;
    int VertexID = 0;

    PlayerID owner = NO_PLAYER;
    BuildingType building = BuildingType::NONE;
    std::vector<EdgeID> edges;

    friend class Board;

    void connectEdge(EdgeID edge);

public:
    Vertex(int x, int y);
    Vertex(const VertexCoordinate& vc);

    PlayerID getOwner() const;
    BuildingType getBuilding() const;
    const std::vector<EdgeID>& getEdges() const;

    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }

    auto operator<=>(const Vertex& other) const = default;

    bool isOccupied() const;
};

// mid vertex (2q+r, 3r)