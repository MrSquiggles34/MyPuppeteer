#include "humanoidSkeleton.h"

HumanoidSkeleton::HumanoidSkeleton() {
	build();
}

void HumanoidSkeleton::build() {
	Joint * root = getRoot();

	// Pelvis
	auto pelvis = std::make_unique<Joint>("Pelvis");
	Joint * pelvisPtr = pelvis.get();

	pelvis->setPosition(glm::vec3(0, 100, 0));
	root->addChild(std::move(pelvis));

	// Spine
	auto spine = std::make_unique<Joint>("Spine");
	Joint * spinePtr = spine.get();

	spine->setPosition(glm::vec3(0, 25, 0));
	pelvisPtr->addChild(std::move(spine));

	// Chest
	auto chest = std::make_unique<Joint>("Chest");
	Joint * chestPtr = chest.get();

	chest->setPosition(glm::vec3(0, 35, 0));
	spinePtr->addChild(std::move(chest));

	// Neck
	auto neck = std::make_unique<Joint>("Neck");
	Joint * neckPtr = neck.get();

	neck->setPosition(glm::vec3(0, 35, 0));
	chestPtr->addChild(std::move(neck));

	// Head
	auto head = std::make_unique<Joint>("Head");
	head->setPosition(glm::vec3(0, 15, 0));
	neckPtr->addChild(std::move(head));

	// Left arm
	auto leftShoulder = std::make_unique<Joint>("LeftShoulder");
	Joint * leftShoulderPtr = leftShoulder.get();

	leftShoulder->setPosition(glm::vec3(-25, 25, 0));
	chestPtr->addChild(std::move(leftShoulder));

	auto leftElbow = std::make_unique<Joint>("LeftElbow");
	Joint * leftElbowPtr = leftElbow.get();

	leftElbow->setPosition(glm::vec3(-35, 0, 0));
	leftShoulderPtr->addChild(std::move(leftElbow));

	auto leftWrist = std::make_unique<Joint>("LeftWrist");
	Joint * leftWristPtr = leftWrist.get();

	leftWrist->setPosition(glm::vec3(-30, 0, 0));
	leftElbowPtr->addChild(std::move(leftWrist));

	// Left hand
	auto leftHand = std::make_unique<Joint>("LeftHand");
	leftHand->setPosition(glm::vec3(-25, 0, 0));
	leftWristPtr->addChild(std::move(leftHand));

	// Right arm
	auto rightShoulder = std::make_unique<Joint>("RightShoulder");
	Joint * rightShoulderPtr = rightShoulder.get();

	rightShoulder->setPosition(glm::vec3(25, 25, 0));
	chestPtr->addChild(std::move(rightShoulder));

	auto rightElbow = std::make_unique<Joint>("RightElbow");
	Joint * rightElbowPtr = rightElbow.get();

	rightElbow->setPosition(glm::vec3(35, 0, 0));
	rightShoulderPtr->addChild(std::move(rightElbow));

	auto rightWrist = std::make_unique<Joint>("RightWrist");
	Joint * rightWristPtr = rightWrist.get();

	rightWrist->setPosition(glm::vec3(30, 0, 0));
	rightElbowPtr->addChild(std::move(rightWrist));

	// Right hand
	auto rightHand = std::make_unique<Joint>("RightHand");
	rightHand->setPosition(glm::vec3(25, 0, 0));
	rightWristPtr->addChild(std::move(rightHand));
}
