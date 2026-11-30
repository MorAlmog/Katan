#pragma once

#include "Board\Hexagon.h"
#include "Board\Vertex.h"
#include "Board\Edge.h"

#include <map>
#include <vector>
#include <utility>

class Board {
private:
    int radius = 2;
    std::vector<Hexagon> hexagons;
    std::vector<Vertex> vertices;
    std::map<VertexCoordinate, VertexID> vertexMap;
    std::vector<Edge> edges;

    std::vector<Coordinate> generateCoordinates() const;
    //void generateVertices();
    void generateVertices(const std::vector<Coordinate>& coordinates);
    void generateEdges();
    void generateHexagons();
    void connectBoard();

public:
    Board(int radius = 2);

    const std::vector<Vertex>& getVertices() const {
        return vertices;
    }
};