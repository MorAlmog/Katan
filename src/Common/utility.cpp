#include "Common\utility.h"
#include <iostream>

namespace util {

	void printVertices(const std::vector<Vertex>& v) {
		std::cout << "Vertices:\n";
		for (const Vertex vec : v) {
			std::cout << '(' << vec.getX() << "," << vec.getY() << ")\n";
		}
	}
}
