#include "skeleton.h"

Skeleton::Skeleton() {
	root = std::make_unique<Joint>("Root");
}

// Joint look up ---------------------------------------------
Joint * Skeleton::findJoint(const std::string & name) {
	return findJointRecursive(root.get(), name);
}

const Joint * Skeleton::findJoint(const std::string & name) const {
	return findJointRecursive(root.get(), name);
}

// Getters & Setters -------------------------------------------
Joint * Skeleton::getRoot() {
	return root.get();
}

const Joint * Skeleton::getRoot() const {
	return root.get();
}

void Skeleton::draw() {
	if (root) {
		root->draw();
	}
}

// Joint look up recursive helper --------------------------------
Joint * Skeleton::findJointRecursive(
	Joint * joint,
	const std::string & name) {
	if (joint == nullptr) {
		return nullptr;
	}

	// Check the current joint.
	if (joint->getName() == name) {
		return joint;
	}

	// Search each child.
	for (const auto & child : joint->getChildren()) {
		Joint * childJoint = dynamic_cast<Joint *>(child.get());

		if (childJoint != nullptr) {
			Joint * result = findJointRecursive(childJoint, name);

			if (result != nullptr) {
				return result;
			}
		}
	}

	return nullptr;
}

const Joint * Skeleton::findJointRecursive(
	const Joint * joint,
	const std::string & name) const {
	if (joint == nullptr) {
		return nullptr;
	}

	if (joint->getName() == name) {
		return joint;
	}

	for (const auto & child : joint->getChildren()) {
		const Joint * childJoint = dynamic_cast<const Joint *>(child.get());

		if (childJoint != nullptr) {
			const Joint * result = findJointRecursive(childJoint, name);

			if (result != nullptr) {
				return result;
			}
		}
	}

	return nullptr;
}
