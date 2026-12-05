#pragma once

#include <vector>

class Vertex;
class HexCoordinate;

namespace util {
	void printVertices(const std::vector<Vertex>& v);
	void printHexCoordinates(const std::vector<HexCoordinate>& coord);
}
