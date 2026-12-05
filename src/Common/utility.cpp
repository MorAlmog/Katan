#include "Common/utility.h"
#include "Board/Vertex.h"
#include "Board/HexCoordinate.h"

#include <iostream>

namespace util {

	void printVertices(const std::vector<Vertex>& v) {
		std::cout << "Vertices:\n";
		for (const Vertex& vec : v) {
			std::cout << "id:" << vec.getID();
			std::cout << ", (" << vec.getX() << "," << vec.getY() << ")\n";
		}
	}
	void printHexCoordinates(const std::vector<HexCoordinate>& coord) {
		std::cout << "Coordinates:\n";
		for (const HexCoordinate& c : coord) {
			std::cout << '(' << c.getQ() << "," << c.getR() << ")\n";
		}
	}
}
