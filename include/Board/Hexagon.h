#pragma once

#include <array>
#include "Common/Types.h"
#include "Common/Resource.h"
#include "Board/Coordinate.h"

class Hexagon {
private:
    Coordinate coordinate;
    Resource resource = Resource::NONE;
    int number = 0;

    std::array<VertexID, 6> verticesID;
    std::array<EdgeID, 6> edgesID;

public:
    Hexagon(
        Coordinate coordinate,
        const std::array<VertexID, 6>& verticesID,
        const std::array<EdgeID, 6>& edgesID
    );

    Coordinate getCoordinate() const;
    Resource getResource() const;
    int getNumber() const;

    VertexID getVertex(int index) const;
    EdgeID getEdge(int index) const;

    void setResource(Resource resource);
    void setNumber(int number);
};

