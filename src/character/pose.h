#pragma once

#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>

struct JointPose {
	std::string jointName;
	glm::quat rotation { 1.0f, 0.0f, 0.0f, 0.0f };
};

struct Pose {
	std::string name;
	std::vector<JointPose> joints;
};
