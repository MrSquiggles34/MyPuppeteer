#include "puppeteerController.h"

glm::quat makeRotation(
	float xDegrees,
	float yDegrees,
	float zDegrees) {
	glm::quat x = glm::angleAxis(
		ofDegToRad(xDegrees),
		glm::vec3(1, 0, 0));

	glm::quat y = glm::angleAxis(
		ofDegToRad(yDegrees),
		glm::vec3(0, 1, 0));

	glm::quat z = glm::angleAxis(
		ofDegToRad(zDegrees),
		glm::vec3(0, 0, 1));

	return glm::normalize(z * y * x);
}


PuppeteerController::PuppeteerController(Skeleton & skeleton)
	: skeleton(skeleton) {
	applyPose();
}

// MARK: Head controls
void PuppeteerController::setHeadYaw(float degrees) {
	headYaw = ofClamp(degrees, -90.0f, 90.0f);
	applyPose();
}

void PuppeteerController::setHeadPitch(float degrees) {
	headPitch = ofClamp(degrees, -60.0f, 60.0f);
	applyPose();
}

void PuppeteerController::setHeadRoll(float degrees) {
	headRoll = ofClamp(degrees, -45.0f, 45.0f);
	applyPose();
}

// Neck setters

void PuppeteerController::setNeckYaw(float degrees) {
	neckYaw = ofClamp(degrees, -60.0f, 60.0f);
	applyPose();
}

void PuppeteerController::setNeckPitch(float degrees) {
	neckPitch = ofClamp(degrees, -45.0f, 45.0f);
	applyPose();
}

void PuppeteerController::setNeckRoll(float degrees) {
	neckRoll = ofClamp(degrees, -30.0f, 30.0f);
	applyPose();
}

// Chest setters

void PuppeteerController::setChestBend(float degrees) {
	chestBend = ofClamp(degrees, -45.0f, 45.0f);
	applyPose();
}

void PuppeteerController::setChestTwist(float degrees) {
	chestTwist = ofClamp(degrees, -45.0f, 45.0f);
	applyPose();
}

void PuppeteerController::setChestSideBend(float degrees) {
	chestSideBend = ofClamp(degrees, -30.0f, 30.0f);
	applyPose();
}

void PuppeteerController::setLeftShoulderFlexion(float degrees) {
	leftShoulderFlexion = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setLeftShoulderAbduction(float degrees) {
	leftShoulderAbduction = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setLeftShoulderTwist(float degrees) {
	leftShoulderTwist = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setLeftElbowBend(float degrees) {
	leftElbowBend = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setRightShoulderFlexion(float degrees) {
	rightShoulderFlexion = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setRightShoulderAbduction(float degrees) {
	rightShoulderAbduction = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setRightShoulderTwist(float degrees) {
	rightShoulderTwist = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

void PuppeteerController::setRightElbowBend(float degrees) {
	rightElbowBend = ofClamp(degrees, -90.0f, 180.0f);
	applyPose();
}

// MARK: Spine controls

void PuppeteerController::setSpineBend(float degrees) {
	spineBend = ofClamp(degrees, -45.0f, 45.0f);
	applyPose();
}

void PuppeteerController::setLeftWristFlexion(float degrees) {
	leftWristFlexion = ofClamp(degrees, -80.0f, 80.0f);
	applyPose();
}

void PuppeteerController::setLeftWristDeviation(float degrees) {
	leftWristDeviation = ofClamp(degrees, -30.0f, 30.0f);
	applyPose();
}

void PuppeteerController::setRightWristFlexion(float degrees) {
	rightWristFlexion = ofClamp(degrees, -80.0f, 80.0f);
	applyPose();
}

void PuppeteerController::setRightWristDeviation(float degrees) {
	rightWristDeviation = ofClamp(degrees, -30.0f, 30.0f);
	applyPose();
}

// MARK: Getters

float PuppeteerController::getHeadYaw() const {
	return headYaw;
}

float PuppeteerController::getHeadPitch() const {
	return headPitch;
}

float PuppeteerController::getHeadRoll() const {
	return headRoll;
}

float PuppeteerController::getNeckYaw() const {
	return neckYaw;
}

float PuppeteerController::getNeckPitch() const {
	return neckPitch;
}

float PuppeteerController::getNeckRoll() const {
	return neckRoll;
}

float PuppeteerController::getChestBend() const {
	return chestBend;
}

float PuppeteerController::getChestTwist() const {
	return chestTwist;
}

float PuppeteerController::getChestSideBend() const {
	return chestSideBend;
}

float PuppeteerController::getSpineBend() const {
	return spineBend;
}

float PuppeteerController::getLeftShoulderFlexion() const {
	return leftShoulderFlexion;
}

float PuppeteerController::getLeftShoulderAbduction() const {
	return leftShoulderAbduction;
}

float PuppeteerController::getLeftShoulderTwist() const {
	return leftShoulderTwist;
}

float PuppeteerController::getLeftElbowBend() const {
	return leftElbowBend;
}

float PuppeteerController::getRightShoulderFlexion() const {
	return rightShoulderFlexion;
}

float PuppeteerController::getRightShoulderAbduction() const {
	return rightShoulderAbduction;
}

float PuppeteerController::getRightShoulderTwist() const {
	return rightShoulderTwist;
}

float PuppeteerController::getRightElbowBend() const {
	return rightElbowBend;
}

float PuppeteerController::getLeftWristFlexion() const {
	return leftWristFlexion;
}

float PuppeteerController::getLeftWristDeviation() const {
	return leftWristDeviation;
}

float PuppeteerController::getRightWristFlexion() const {
	return rightWristFlexion;
}

float PuppeteerController::getRightWristDeviation() const {
	return rightWristDeviation;
}

// MARK: Pose application

void PuppeteerController::applyPose() {
	Joint * head = skeleton.findJoint("Head");
	Joint * spine = skeleton.findJoint("Spine");

	if (head) {
		head->setRotation(
			makeRotation(headPitch, headYaw, headRoll));
	}

	if (spine) {
		spine->setRotation(
			makeRotation(0.0f, 0.0f, spineBend));
	}

	Joint * neck = skeleton.findJoint("Neck");
	Joint * chest = skeleton.findJoint("Chest");

	if (neck) {
		neck->setRotation(
			makeRotation(neckPitch, neckYaw, neckRoll));
	}

	if (chest) {
		chest->setRotation(
			makeRotation(chestSideBend, chestTwist, chestBend));
	}

	Joint * leftShoulder = skeleton.findJoint("LeftShoulder");
	Joint * leftElbow = skeleton.findJoint("LeftElbow");

	if (leftShoulder) {
		leftShoulder->setRotation(
			makeRotation(leftShoulderAbduction, leftShoulderTwist, leftShoulderFlexion));
	}

	if (leftElbow) {
		leftElbow->setRotation(
			makeRotation(0.0f, 0.0f, leftElbowBend));
	}

	Joint * rightShoulder = skeleton.findJoint("RightShoulder");
	Joint * rightElbow = skeleton.findJoint("RightElbow");

	if (rightShoulder) {
		rightShoulder->setRotation(
			makeRotation(rightShoulderAbduction, rightShoulderTwist, rightShoulderFlexion));
	}

	if (rightElbow) {
		rightElbow->setRotation(
			makeRotation(0.0f, 0.0f, rightElbowBend));
	}

	Joint * leftWrist = skeleton.findJoint("LeftWrist");
	Joint * rightWrist = skeleton.findJoint("RightWrist");

	if (leftWrist) {
		leftWrist->setRotation(
			makeRotation(
				0.0f,
				leftWristDeviation,
				leftWristFlexion));
	}

	if (rightWrist) {
		rightWrist->setRotation(
			makeRotation(
				0.0f,
				rightWristDeviation,
				rightWristFlexion));
	}
}

