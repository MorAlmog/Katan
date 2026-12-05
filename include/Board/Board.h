#pragma once

#include "Board/Hexagon.h"
#include "Board/Vertex.h"
#include "Board/Edge.h"
#include "Common/Types.h"

#include <map>
#include <vector>
#include <algorithm>
#include <utility>
#include <cstddef>

class Board {
private:
    int radius = 2;
    static constexpr int MAX_RADIUS = 100;
    static constexpr int MIN_RADIUS = 0;

    std::vector<Vertex> vertices;
    std::map<VertexCoordinate, VertexID> vertexMap;

    using EdgeKey = std::pair<VertexID, VertexID>;
    std::vector<Edge> edges;
    std::map<EdgeKey, EdgeID> edgeMap;

    std::vector<Hexagon> hexagons;

public:
    Board(int radius = 2);
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;

    // no cpoying
    Board(Board&&) = delete;
    Board& operator=(Board&&) = delete;
    // no moving
    const std::vector<Vertex>& getVertices() const {
        return vertices;
    }

    void printVertices() const;
    void printEdges() const;

private:

    std::size_t expectedVertexCount() const;
    std::size_t expectedEdgeCount() const;
    std::size_t expectedHexagonCount() const;

    std::vector<HexCoordinate> generateHexCoordinates() const;
    void generateVertices(const std::vector<HexCoordinate>& coordinates);
    void generateEdges(const std::vector<HexCoordinate>& hexCoordinates);
    void generateHexagons();

    void validateRadius() const;
    void validateBoard() const;
    void validateVertices() const;
    void validateEdges() const;
    void connectBoard();

    static EdgeKey makeEdgeKey(VertexID v1, VertexID v2) {
        return { std::min(v1, v2), std::max(v1, v2) };
    }

    using DiscoveredEdges = std::map<EdgeCoordinate, EdgeKey>;
    DiscoveredEdges discoverEdges() const;
    void enumerateEdges(const DiscoveredEdges& discovered, const std::vector<HexCoordinate>& hexCoordinates);
};