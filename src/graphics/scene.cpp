#include "scene.h"

Scene::Scene()
	: puppeteerController(skeleton) {
}

Scene::~Scene() {
	headYawSlider.removeListener(this, &Scene::onHeadYawChanged);
	headPitchSlider.removeListener(this, &Scene::onHeadPitchChanged);
	headRollSlider.removeListener(this, &Scene::onHeadRollChanged);
	spineBendSlider.removeListener(this, &Scene::onSpineBendChanged);
	neckYawSlider.removeListener(this, &Scene::onNeckYawChanged);
	neckPitchSlider.removeListener(this, &Scene::onNeckPitchChanged);
	neckRollSlider.removeListener(this, &Scene::onNeckRollChanged);
	chestBendSlider.removeListener(this, &Scene::onChestBendChanged);
	chestTwistSlider.removeListener(this, &Scene::onChestTwistChanged);
	chestSideBendSlider.removeListener(this, &Scene::onChestSideBendChanged);
	leftShoulderFlexionSlider.removeListener(this, &Scene::onLeftShoulderFlexionChanged);
	leftShoulderAbductionSlider.removeListener(this, &Scene::onLeftShoulderAbductionChanged);
	leftShoulderTwistSlider.removeListener(this, &Scene::onLeftShoulderTwistChanged);
	leftElbowBendSlider.removeListener(this, &Scene::onLeftElbowBendChanged);
	leftWristFlexionSlider.removeListener(this, &Scene::onLeftWristFlexionChanged);
	leftWristDeviationSlider.removeListener(this, &Scene::onLeftWristDeviationChanged);
	rightShoulderFlexionSlider.removeListener(this, &Scene::onRightShoulderFlexionChanged);
	rightShoulderAbductionSlider.removeListener(this, &Scene::onRightShoulderAbductionChanged);
	rightShoulderTwistSlider.removeListener(this, &Scene::onRightShoulderTwistChanged);
	rightElbowBendSlider.removeListener(this, &Scene::onRightElbowBendChanged);
	rightWristFlexionSlider.removeListener(this, &Scene::onRightWristFlexionChanged);
	rightWristDeviationSlider.removeListener(this, &Scene::onRightWristDeviationChanged);

}

//--------------------------------------------------------------
void Scene::setup() {
	resetCamera();

	setupPuppeteerGui();
}


//--------------------------------------------------------------
void Scene::update(float deltaTime) {
}

//--------------------------------------------------------------
void Scene::resetCamera() {
	camera.reset();
	camera.setDistance(500);
	camera.setNearClip(1);
	camera.setFarClip(5000);
}

//--------------------------------------------------------------
void Scene::keyPressed(int key) {

	switch (key) {

	// Reset camera
	case 'R':
	case 'r':
		resetCamera();
		break;

	// Toggle debug overlay
	case 'D':
	case 'd':
		showDebug = !showDebug;
		break;

	// Head yaw
	case 'A':
	case 'a':
		puppeteerController.setHeadYaw(
			puppeteerController.getHeadYaw() - 5.0f);
		break;

	case 'S':
	case 's':
		puppeteerController.setHeadYaw(
			puppeteerController.getHeadYaw() + 5.0f);
		break;

	// Spine bend
	case 'W':
	case 'w':
		puppeteerController.setSpineBend(
			puppeteerController.getSpineBend() - 5.0f);
		break;

	case 'X':
	case 'x':
		puppeteerController.setSpineBend(
			puppeteerController.getSpineBend() + 5.0f);
		break;

	// Capture current pose
	case 'P':
	case 'p':
		testPose = PoseUtils::capturePose(skeleton, "Test Pose");

		ofLogNotice() << "Captured pose: "
					  << testPose.name
					  << " (" << testPose.joints.size()
					  << " joints)";
		break;

	// Restore captured pose
	case 'O':
	case 'o':
		if (PoseUtils::applyPose(skeleton, testPose)) {
			ofLogNotice() << "Restored pose: " << testPose.name;
		} else {
			ofLogError() << "Could not restore pose.";
		}
		break;
	}
}

//--------------------------------------------------------------
void Scene::draw() {

	ofEnableDepthTest();

	camera.begin();

	drawGrid();
	drawAxes();
	drawOrigin();

	skeletonRenderer.draw(skeleton);

	camera.end();

	ofDisableDepthTest();
	puppeteerPanel.draw();

	if (showDebug) {
		drawDebugOverlay();
	}
}

//--------------------------------------------------------------
void Scene::drawGrid() {
	const float size = 500;
	const float minorSpacing = 25;
	const float majorSpacing = 100;

	for (float i = -size; i <= size; i += minorSpacing) {
		bool major = (static_cast<int>(i) % static_cast<int>(majorSpacing)) == 0;

		if (major) {
			ofSetColor(100);
		} else {
			ofSetColor(55);
		}

		ofDrawLine(i, 0, -size, i, 0, size);
		ofDrawLine(-size, 0, i, size, 0, i);
	}
}

//--------------------------------------------------------------
void Scene::drawAxes() {
	ofSetLineWidth(3);

	// X axis
	ofSetColor(255, 70, 70);
	ofDrawLine(0, 0, 0, 150, 0, 0);

	// Y axis
	ofSetColor(70, 255, 70);
	ofDrawLine(0, 0, 0, 0, 150, 0);

	// Z axis
	ofSetColor(70, 120, 255);
	ofDrawLine(0, 0, 0, 0, 0, 150);

	ofSetLineWidth(1);
}

//--------------------------------------------------------------
void Scene::drawOrigin() {
	ofSetColor(255, 220, 80);
	ofDrawSphere(0, 0, 0, 5);
}

//--------------------------------------------------------------
void Scene::drawDebugOverlay() {
	glm::vec3 position = camera.getPosition();

	string debugText = "Virtual Puppeteer - Development View\n"
					   "FPS: "
		+ ofToString(ofGetFrameRate(), 1) + "\n"
											"Camera Position: "
		+ ofToString(position.x, 1) + ", " + ofToString(position.y, 1) + ", " + ofToString(position.z, 1) + "\n"
																											"\n"
																											"Controls:\n"
																											"Left Mouse: Orbit\n"
																											"Right Mouse: Pan\n"
																											"Scroll: Zoom\n"
																											"R: Reset Camera\n"
																											"D: Toggle Debug";

	ofSetColor(255);
	ofDrawBitmapStringHighlight(debugText, 20, 20);
}

//--------------------------------------------------------------
void Scene::rotateJoint(
	const std::string & jointName,
	const glm::vec3 & axis,
	float degrees) {
	Joint * joint = skeleton.findJoint(jointName);

	if (joint == nullptr) {
		ofLogWarning("Scene")
			<< "Joint not found: " << jointName;
		return;
	}

	glm::quat deltaRotation = glm::angleAxis(
		ofDegToRad(degrees),
		glm::normalize(axis));

	joint->setRotation(
		glm::normalize(deltaRotation * joint->getRotation()));
}

// GUI functions ---------------------------------------------------------------
void Scene::setupPuppeteerGui() {
	puppeteerPanel.setup("Puppeteer");

	// Head
	headGroup.setup("Head");
	headGroup.add(headYawSlider.setup("Head Yaw", 0.0f, -90.0f, 90.0f));
	headGroup.add(headPitchSlider.setup("Head Pitch", 0.0f, -60.0f, 60.0f));
	headGroup.add(headRollSlider.setup("Head Roll", 0.0f, -45.0f, 45.0f));
	puppeteerPanel.add(&headGroup);

	// Neck
	neckGroup.setup("Neck");
	neckGroup.add(neckYawSlider.setup("Yaw", 0.0f, -60.0f, 60.0f));
	neckGroup.add(neckPitchSlider.setup("Pitch", 0.0f, -45.0f, 45.0f));
	neckGroup.add(neckRollSlider.setup("Roll", 0.0f, -30.0f, 30.0f));
	puppeteerPanel.add(&neckGroup);

	// Chest
	chestGroup.setup("Chest");
	chestGroup.add(chestBendSlider.setup("Bend", 0.0f, -45.0f, 45.0f));
	chestGroup.add(chestTwistSlider.setup("Twist", 0.0f, -45.0f, 45.0f));
	chestGroup.add(chestSideBendSlider.setup("Side Bend", 0.0f, -30.0f, 30.0f));
	puppeteerPanel.add(&chestGroup);

	torsoGroup.setup("Torso");
	torsoGroup.add(spineBendSlider.setup("Spine Bend", 0.0f, -45.0f, 45.0f));
	puppeteerPanel.add(&torsoGroup);

	leftArmGroup.setup("Left Arm");
	leftArmGroup.add(leftShoulderFlexionSlider.setup("Left Shoulder Flexion", 0.0f, -90.0f, 180.0f));
	leftArmGroup.add(leftShoulderAbductionSlider.setup("Left Shoulder Abduction", 0.0f, -90.0f, 180.0f));
	leftArmGroup.add(leftShoulderTwistSlider.setup("Left Shoulder Twist", 0.0f, -90.0f, 180.0f));
	leftArmGroup.add(leftElbowBendSlider.setup("Left Elbow Bend", 0.0f, -90.0f, 180.0f));
	leftArmGroup.add(leftWristFlexionSlider.setup("Wrist Flexion", 0.0f, -80.0f, 80.0f));
	leftArmGroup.add(leftWristDeviationSlider.setup("Wrist Deviation", 0.0f, -30.0f, 30.0f));
	puppeteerPanel.add(&leftArmGroup);

	rightArmGroup.setup("Right Arm");
	rightArmGroup.add(rightShoulderFlexionSlider.setup("Right Shoulder Flexion", 0.0f, -90.0f, 180.0f));
	rightArmGroup.add(rightShoulderAbductionSlider.setup("Right Shoulder Abduction", 0.0f, -90.0f, 180.0f));
	rightArmGroup.add(rightShoulderTwistSlider.setup("Right Shoulder Twist", 0.0f, -90.0f, 180.0f));
	rightArmGroup.add(rightElbowBendSlider.setup("Right Elbow Bend", 0.0f, -90.0f, 180.0f));
	rightArmGroup.add(rightWristFlexionSlider.setup("Wrist Flexion", 0.0f, -80.0f, 80.0f));
	rightArmGroup.add(rightWristDeviationSlider.setup("Wrist Deviation", 0.0f, -30.0f, 30.0f));
	puppeteerPanel.add(&rightArmGroup);

	headYawSlider.addListener(this, &Scene::onHeadYawChanged);
	headPitchSlider.addListener(this, &Scene::onHeadPitchChanged);
	headRollSlider.addListener(this, &Scene::onHeadRollChanged);
	spineBendSlider.addListener(this, &Scene::onSpineBendChanged);

	neckYawSlider.addListener(this, &Scene::onNeckYawChanged);
	neckPitchSlider.addListener(this, &Scene::onNeckPitchChanged);
	neckRollSlider.addListener(this, &Scene::onNeckRollChanged);

	chestBendSlider.addListener(this, &Scene::onChestBendChanged);
	chestTwistSlider.addListener(this, &Scene::onChestTwistChanged);
	chestSideBendSlider.addListener(this, &Scene::onChestSideBendChanged);

	leftShoulderFlexionSlider.addListener(this, &Scene::onLeftShoulderFlexionChanged);
	leftShoulderAbductionSlider.addListener(this, &Scene::onLeftShoulderAbductionChanged);
	leftShoulderTwistSlider.addListener(this, &Scene::onLeftShoulderTwistChanged);
	leftElbowBendSlider.addListener(this, &Scene::onLeftElbowBendChanged);

	rightShoulderFlexionSlider.addListener(this, &Scene::onRightShoulderFlexionChanged);
	rightShoulderAbductionSlider.addListener(this, &Scene::onRightShoulderAbductionChanged);
	rightShoulderTwistSlider.addListener(this, &Scene::onRightShoulderTwistChanged);
	rightElbowBendSlider.addListener(this, &Scene::onRightElbowBendChanged);

	leftWristFlexionSlider.addListener(this, &Scene::onLeftWristFlexionChanged);
	leftWristDeviationSlider.addListener(this, &Scene::onLeftWristDeviationChanged);

	rightWristFlexionSlider.addListener(this, &Scene::onRightWristFlexionChanged);
	rightWristDeviationSlider.addListener(this, &Scene::onRightWristDeviationChanged);
 
}

void Scene::onHeadYawChanged(float & value) {
	puppeteerController.setHeadYaw(value);
}

void Scene::onHeadPitchChanged(float & value) {
	puppeteerController.setHeadPitch(value);
}

void Scene::onHeadRollChanged(float & value) {
	puppeteerController.setHeadRoll(value);
}

void Scene::onSpineBendChanged(float & value) {
	puppeteerController.setSpineBend(value);
}

void Scene::onNeckYawChanged(float & value) {
	puppeteerController.setNeckYaw(value);
}

void Scene::onNeckPitchChanged(float & value) {
	puppeteerController.setNeckPitch(value);
}

void Scene::onNeckRollChanged(float & value) {
	puppeteerController.setNeckRoll(value);
}

void Scene::onChestBendChanged(float & value) {
	puppeteerController.setChestBend(value);
}

void Scene::onChestTwistChanged(float & value) {
	puppeteerController.setChestTwist(value);
}

void Scene::onChestSideBendChanged(float & value) {
	puppeteerController.setChestSideBend(value);
}

void Scene::onLeftShoulderFlexionChanged(float & value) {
	puppeteerController.setLeftShoulderFlexion(value);
}

void Scene::onLeftShoulderAbductionChanged(float & value) {
	puppeteerController.setLeftShoulderAbduction(value);
}

void Scene::onLeftShoulderTwistChanged(float & value) {
	puppeteerController.setLeftShoulderTwist(value);
}

void Scene::onLeftElbowBendChanged(float & value) {
	puppeteerController.setLeftElbowBend(value);
}

void Scene::onRightShoulderFlexionChanged(float & value) {
	puppeteerController.setRightShoulderFlexion(value);
}

void Scene::onRightShoulderAbductionChanged(float & value) {
	puppeteerController.setRightShoulderAbduction(value);
}

void Scene::onRightShoulderTwistChanged(float & value) {
	puppeteerController.setRightShoulderTwist(value);
}

void Scene::onRightElbowBendChanged(float & value) {
	puppeteerController.setRightElbowBend(value);
}

void Scene::onLeftWristFlexionChanged(float & value) {
	puppeteerController.setLeftWristFlexion(value);
}

void Scene::onLeftWristDeviationChanged(float & value) {
	puppeteerController.setLeftWristDeviation(value);
}

void Scene::onRightWristFlexionChanged(float & value) {
	puppeteerController.setRightWristFlexion(value);
}

void Scene::onRightWristDeviationChanged(float & value) {
	puppeteerController.setRightWristDeviation(value);
}
