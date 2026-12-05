#pragma once

#include <array>
#include "Common/Types.h"
#include "Common/Resource.h"
#include "Board/HexCoordinate.h"

class Hexagon {
private:
    HexagonID id;
    HexCoordinate coordinate;
    Resource resource = Resource::NONE;
    int number = 0;

    std::array<VertexID, 6> vertexIDs;
    std::array<EdgeID, 6> edgeIDs;

public:
    Hexagon(
        HexCoordinate coordinate,
        const std::array<VertexID, 6>& vertexIDs,
        const std::array<EdgeID, 6>& edgeIDs
    );

    HexCoordinate getCoordinate() const;
    Resource getResource() const;
    int getNumber() const;

    VertexID getVertexID(int index) const;
    EdgeID getEdgeID(int index) const;

    void setResource(Resource resource);
    void setNumber(int number);
};

