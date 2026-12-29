#pragma once

#include "../character/skeleton.h"

class SkeletonRenderer {
public:
	void draw(const Skeleton & skeleton);

private:
	void drawJointHierarchy(
		const Joint & joint,
		const glm::vec3 * parentPosition);
};
