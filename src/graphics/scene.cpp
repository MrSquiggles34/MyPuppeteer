#include "scene.h"

//--------------------------------------------------------------
void Scene::setup() {
	resetCamera();

	// Move the entire character.
	characterRoot.setPosition(glm::vec3(100, 0, 0));

	// Create torso.
	auto torso = std::make_unique<BoxObject>(60.0f);
	torso->setPosition(glm::vec3(0, 100, 0));

	// Create head.
	auto head = std::make_unique<BoxObject>(35.0f);

	// Keep a non-owning pointer for testing.
	BoxObject * headPtr = head.get();

	head->setPosition(glm::vec3(0, 70, 0));

	head->setRotation(
		glm::angleAxis(
			ofDegToRad(15.0f),
			glm::vec3(0, 1, 0)));

	torso->addChild(std::move(head));

	// Create left arm.
	auto leftArm = std::make_unique<BoxObject>(25.0f);

	leftArm->setPosition(glm::vec3(-55, 0, 0));
	leftArm->setScale(glm::vec3(0.5f, 1.5f, 0.5f));

	torso->addChild(std::move(leftArm));

	// Create right arm.
	auto rightArm = std::make_unique<BoxObject>(25.0f);

	rightArm->setPosition(glm::vec3(55, 0, 0));
	rightArm->setScale(glm::vec3(0.5f, 1.5f, 0.5f));

	torso->addChild(std::move(rightArm));

	// Add torso to character root.
	characterRoot.addChild(std::move(torso));

	// --------------------------------
	// Coordinate conversion experiment
	// --------------------------------

	glm::vec3 audiencePosition(300, 170, 200);

	glm::vec3 headWorldPosition = headPtr->getWorldPosition();

	glm::vec3 audienceRelativeToHead = headPtr->worldToLocal(audiencePosition);

	glm::vec3 reconstructedWorldPosition = headPtr->localToWorld(audienceRelativeToHead);

	ofLogNotice("Scene")
		<< "Head world position: "
		<< headWorldPosition.x << ", "
		<< headWorldPosition.y << ", "
		<< headWorldPosition.z;

	ofLogNotice("Scene")
		<< "Audience relative to head: "
		<< audienceRelativeToHead.x << ", "
		<< audienceRelativeToHead.y << ", "
		<< audienceRelativeToHead.z;

	ofLogNotice("Scene")
		<< "Reconstructed audience position: "
		<< reconstructedWorldPosition.x << ", "
		<< reconstructedWorldPosition.y << ", "
		<< reconstructedWorldPosition.z;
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
	if (key == 'r' || key == 'R') {
		resetCamera();
	}

	if (key == 'd' || key == 'D') {
		showDebug = !showDebug;
	}
}

//--------------------------------------------------------------
void Scene::draw() {
	camera.begin();

	drawGrid();
	drawAxes();
	drawOrigin();

	characterRoot.draw();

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


