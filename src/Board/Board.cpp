#include "Board/Board.h"
#include <iostream>

Board::Board(int radius) : radius(radius) {
    std::cout << "Board -> generateCoordinates.\n";
    const auto coordinates = generateCoordinates();
    std::cout << "Board -> generateVertices\n";
    generateVertices(coordinates);


    //generateEdges(coordinates);
    //generateHexagons(coordinates);
}

std::vector<Coordinate> Board::generateCoordinates() const {
    std::vector<Coordinate> coordinates;

    for (int r = -radius; r <= radius; r++) {
        for (int q = -radius; q <= radius; q++) {
            if (std::abs(q + r) <= radius) {
                coordinates.emplace_back(q, r);
            }
        }
    }
    return coordinates;
}

void Board::generateVertices(const std::vector<Coordinate>& coordinates) {
    for (const Coordinate& coord : coordinates) {
        for (const VertexCoordinate& vc : coord.calculateVertices()) {

            if (vertexMap.contains(vc))
                continue;

            VertexID id = static_cast<VertexID>(vertices.size());

            vertices.emplace_back(vc);
            vertexMap.emplace(vc, id);
        }
    }
}

void Board::generateEdges() {

}

void Board::generateHexagons() {

}

void Board::connectBoard() {

}