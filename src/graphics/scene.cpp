#include "scene.h"

//--------------------------------------------------------------
void Scene::setup() {
	resetCamera();

	ofEnableDepthTest();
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
	// Camera controls
	if (key == 'r' || key == 'R') {
		resetCamera();
	}

	if (key == 'd' || key == 'D') {
		showDebug = !showDebug;
	}

	// Head controls
	if (key == 'a' || key == 'A') {
		rotateJoint("Head", glm::vec3(0, 1, 0), -5.0f);
	}

	if (key == 's' || key == 'S') {
		rotateJoint("Head", glm::vec3(0, 1, 0), 5.0f);
	}

	// Spine controls
	if (key == 'w' || key == 'W') {
		rotateJoint("Spine", glm::vec3(0, 0, 1), 5.0f);
	}

	if (key == 'x' || key == 'X') {
		rotateJoint("Spine", glm::vec3(0, 0, 1), -5.0f);
	}
}

//--------------------------------------------------------------
void Scene::draw() {
	camera.begin();

	drawGrid();
	drawAxes();
	drawOrigin();

	skeletonRenderer.draw(skeleton);

	camera.end();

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

