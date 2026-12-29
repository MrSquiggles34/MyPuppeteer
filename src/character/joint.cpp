#include "Joint.h"

Joint::Joint(const std::string & name)
	: name(name) {
}

const std::string & Joint::getName() const {
	return name;
}

void Joint::drawGeometry() {
	// Joints will initially be visualized by the SkeletonRenderer.
}
