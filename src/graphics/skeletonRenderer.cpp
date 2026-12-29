#include "skeletonRenderer.h"

void SkeletonRenderer::draw(const Skeleton & skeleton) {
	const Joint * root = skeleton.getRoot();

	if (root == nullptr) {
		return;
	}

	ofPushStyle();

	ofSetLineWidth(3.0f);
	drawJointHierarchy(*root, nullptr);

	ofPopStyle();
}

void SkeletonRenderer::drawJointHierarchy(const Joint & joint, const glm::vec3 * parentPosition) {
	// Get this joint's position in world space.
	glm::vec3 worldPosition = joint.getWorldPosition();

	// Draw the bone connecting this joint to its parent.
	if (parentPosition != nullptr) {
		ofSetColor(80, 200, 255);
		ofDrawLine(*parentPosition, worldPosition);
	}

	// Draw the joint itself.
	ofSetColor(255, 180, 70);
	ofDrawSphere(worldPosition, 5.0f);

	// Recursively process child joints.
	for (const auto & child : joint.getChildren()) {
		const Joint * childJoint = dynamic_cast<const Joint *>(child.get());

		if (childJoint != nullptr) {
			drawJointHierarchy(*childJoint, &worldPosition);
		}
	}
}
