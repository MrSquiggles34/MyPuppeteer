#include "PoseUtils.h"
#include "Joint.h"

namespace {

void captureJoint(const Joint & joint, Pose & pose) {
	JointPose jointPose;

	jointPose.jointName = joint.getName();
	jointPose.rotation = joint.getRotation();

	pose.joints.push_back(jointPose);

	// Traverse this joint's children.
	for (const auto & child : joint.getChildren()) {
		const Joint * childJoint = dynamic_cast<const Joint *>(child.get());

		if (childJoint) {
			captureJoint(*childJoint, pose);
		}
	}
}

}

namespace PoseUtils {

Pose capturePose(const Skeleton & skeleton, const std::string & name) {
	Pose pose;
	pose.name = name;

	const Joint * root = skeleton.getRoot();

	if (root) {
		captureJoint(*root, pose);
	}

	return pose;
}

bool applyPose(Skeleton & skeleton, const Pose & pose) {

	// First check that every joint in the pose exists.
	for (const JointPose & jointPose : pose.joints) {
		if (!skeleton.findJoint(jointPose.jointName)) {
			return false;
		}
	}

	// Now apply the saved rotations.
	for (const JointPose & jointPose : pose.joints) {
		Joint * joint = skeleton.findJoint(jointPose.jointName);

		joint->setRotation(jointPose.rotation);
	}

	return true;
}

}
