#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetFrameRate(60);
	ofBackground(30);

	scene.setup();
}

//--------------------------------------------------------------
void ofApp::update() {
	float deltaTime = ofGetLastFrameTime();

	scene.update(deltaTime);
}

//--------------------------------------------------------------
void ofApp::draw() {
	scene.draw();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	scene.keyPressed(key);
}
