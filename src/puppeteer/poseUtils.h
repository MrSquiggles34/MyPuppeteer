#pragma once

#include "../character/pose.h"
#include "../character/skeleton.h"

namespace PoseUtils {
	Pose capturePose(const Skeleton & skeleton, const std::string & name);
	bool applyPose(Skeleton & skeleton, const Pose & pose);
}
