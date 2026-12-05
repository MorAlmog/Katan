#include "Board/Board.h"
#include "Common/utility.h"
#include "Common/Exceptions.h"
#include <iostream>
#include <format>
#include <cstdlib>

using katan::exceptions::BoardGenerationError;

Board::Board(int radius) : radius(radius) {
    validateRadius();

    vertices.reserve(expectedVertexCount());
    edges.reserve(expectedEdgeCount());
    hexagons.reserve(expectedHexagonCount());

    std::cout << "Board -> generateCoordinates.\n";
    const auto hexCoordinates = generateHexCoordinates();
    std::cout << "Board -> generateVertices\n";
    generateVertices(hexCoordinates);
    generateEdges(hexCoordinates);
    //generateHexagons(coordinates);
    validateBoard();
}

std::vector<HexCoordinate> Board::generateHexCoordinates() const {
    std::vector<HexCoordinate> hexCoordinates;
    hexCoordinates.reserve(expectedHexagonCount());

    for (int r = -radius; r <= radius; r++) {
        for (int q = -radius; q <= radius; q++) {
            if (std::abs(q + r) <= radius) {
                hexCoordinates.emplace_back(q, r);
            }
        }
    }
    util::printHexCoordinates(hexCoordinates);
    return hexCoordinates;
}

void Board::generateVertices(const std::vector<HexCoordinate>& hexCoordinates) {
    for (const HexCoordinate& coord : hexCoordinates) {
        for (const VertexCoordinate& vc : coord.calculateVertices()) {

            if (vertexMap.contains(vc))
                continue;

            VertexID id = static_cast<VertexID>(vertices.size());

            vertices.emplace_back(vc, id);
            vertexMap.emplace(vc, id);
        }
    }
}

void Board::generateEdges(const std::vector<HexCoordinate>& hexCoordinates) {
    const DiscoveredEdges uniqueEdges = discoverEdges();
    enumerateEdges(uniqueEdges, hexCoordinates);
}

// discover all unique edges
Board::DiscoveredEdges Board::discoverEdges() const {
    DiscoveredEdges discoveredEdges;

    for (const auto& [coord, v1] : vertexMap) {
        int x = coord.getX();
        int y = coord.getY();

        // process only Type A vertices
        if (!coord.isTypeA())
            continue;

        const std::array<VertexCoordinate, 3> neighbours = coord.calculateNeighbours();

        for (const VertexCoordinate& neighbour : neighbours) {
            auto it = vertexMap.find(neighbour);
            if (it == vertexMap.end())
                continue;

            VertexID v2 = it->second;

            EdgeCoordinate position(
                x + neighbour.getX(),
                y + neighbour.getY()
            );

            discoveredEdges.emplace(position, makeEdgeKey(v1, v2));

        }
    }
    return discoveredEdges;
}

// enumerate edges by hexagon traversal
void Board::enumerateEdges(
        const DiscoveredEdges& discovered, 
        const std::vector<HexCoordinate>& hexCoordinates
    ) {

    for (const HexCoordinate& coord : hexCoordinates) {
        for (const EdgeCoordinate& position : coord.calculateEdges()) {

            auto it = discovered.find(position);

            if (it == discovered.end()) {
                throw BoardGenerationError(std::format(
                    "Missing discovered edge at ({}, {})",
                    position.first,
                    position.second));
            }

            const EdgeKey& key = it->second;

            if (edgeMap.contains(key))
                continue;

            const auto& [v1, v2] = key;

            EdgeID id = static_cast<EdgeID>(edges.size());

            edges.emplace_back(v1, v2, id);
            edgeMap.emplace(key, id);
        }
    }

    if (edges.size() != discovered.size()) {
        throw BoardGenerationError(std::format(
            "Edge enumeration incomplete: "
            "discovered {}, enumerated {}",
            discovered.size(),
            edges.size()));
    }
}

void Board::generateHexagons() {

}

void Board::validateRadius() const {
    if (radius < MIN_RADIUS || radius > MAX_RADIUS) {
        throw std::invalid_argument(
            std::format(
                "Invalid board radius: {}. "
                "Expected a radius between {} and {}.",
                radius,
                MIN_RADIUS,
                MAX_RADIUS
            )
        );
    }
}

void Board::validateBoard() const {
    validateVertices();
    validateEdges();

    // TODO - validate Hexagons
    //if (hexagons.size() != expectedHexagons)
    //    throw BoardGenerationError("Invalid hexagon count");
}

void Board::validateVertices() const {
    std::size_t expected = expectedVertexCount();
    if (vertices.size() != expected) {
        throw BoardGenerationError(
            std::format(
                "Invalid vertex count: expected {}, got {}",
                expected, vertices.size()));
    }

    if (vertexMap.size() != vertices.size())
        throw BoardGenerationError("Inconsistent vertex map");

    for (std::size_t i = 0; i < vertices.size(); i++) {
        const Vertex& vertex = vertices[i];

        if (vertex.getID() != static_cast<VertexID>(i)) {
            throw BoardGenerationError(
                "Inconsistent vertex ID");
        }

        auto it = vertexMap.find(vertex.getCoordinates());

        if (it == vertexMap.end() || it->second != vertex.getID()) {
            throw BoardGenerationError(
                "Inconsistent vertex coordinate mapping");
        }
    }
}

void Board::validateEdges() const {
    std::size_t expected = expectedEdgeCount();
    if (edges.size() != expected) {
        throw BoardGenerationError(
            std::format
            ("Invalid edge count: expected {}, got {}",
                expected, edges.size()));
    }

    if (edgeMap.size() != edges.size())
        throw BoardGenerationError("Inconsistent edge map");

    for (std::size_t i = 0; i < edges.size(); ++i) {
        const Edge& edge = edges[i];
        VertexID v1 = edge.getV1();
        VertexID v2 = edge.getV2();

        if (v1 < 0 || v2 < 0 ||
            static_cast<std::size_t>(v1) >= vertices.size() ||
            static_cast<std::size_t>(v2) >= vertices.size()) {

            throw BoardGenerationError(
                "Edge contains an invalid vertex ID");
        }

        const auto c1 = vertices.at(v1).getCoordinates();
        const auto c2 = vertices.at(v2).getCoordinates();
        const auto neighbours = c1.calculateNeighbours();

        if (std::find(neighbours.begin(), neighbours.end(), c2) == neighbours.end()) {
            throw BoardGenerationError(
                "Edge connects non-adjacent vertices");
        }

        if (edge.getID() != static_cast<EdgeID>(i)) {
            throw BoardGenerationError(
                "Inconsistent edge ID");
        }

        const auto key = makeEdgeKey(edge.getV1(), edge.getV2());

        auto it = edgeMap.find(key);

        if (it == edgeMap.end() || it->second != edge.getID()) {
            throw BoardGenerationError(
                "Inconsistent edge mapping");
        }
    }
}

void Board::connectBoard() {

}

std::size_t Board::expectedVertexCount() const {
    const std::size_t r = static_cast<std::size_t>(radius);
    return (6 * (r + 1) * (r + 1));
}
std::size_t Board::expectedEdgeCount() const {
    const std::size_t r = static_cast<std::size_t>(radius);
    return (3 * (r + 1) * (3 * r + 2));
}
std::size_t Board::expectedHexagonCount() const {
    const std::size_t r = static_cast<std::size_t>(radius);
    return (3 * (r * r) + (3 * r + 1));
}

void Board::printVertices() const {
    for (const Vertex& v : vertices) {
        v.print();
    }
}

void Board::printEdges() const {
    for (const Edge& edge : edges)
        edge.print(vertices);
}