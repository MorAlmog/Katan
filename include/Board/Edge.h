#pragma once

#include "Common/Types.h"
#include "Board/Vertex.h"
#include <vector>
#include <array>

class Edge {
private:
    EdgeID id;
    std::array<VertexID, 2> vertexIDs;

    PlayerID owner = NO_PLAYER;
public:
    Edge(VertexID v1, VertexID v2, EdgeID id);

    PlayerID getOwner() const;

    VertexID getV1() const;
    VertexID getV2() const;
    EdgeID getID() const;
    const std::array<VertexID, 2>& getVertexIDs() const {
        return vertexIDs;
    }

    bool isOccupied() const;

    void print(const std::vector<Vertex>& vertices) const;
};

// Ei = (Vi,V_(i+1)mod6)
// E_i(q,r) = (4q+2r, 6r) + EdgeOffset