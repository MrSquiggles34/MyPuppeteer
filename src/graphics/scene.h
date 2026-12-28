#pragma once

#include "ofMain.h"
#include "sceneObject.h"

#include "boxObject.h"
#include "transformNode.h"

class Scene {
	public:
		void setup();
		void update(float deltaTime);
		void draw();

		void keyPressed(int key);

	private:
		ofEasyCam camera;

		// Scene debugging
		bool showDebug = true;
		void drawDebugOverlay();
		void resetCamera();

		// Draw Axis
		void drawGrid();
		void drawAxes();
		void drawOrigin();

		TransformNode characterRoot;
};
