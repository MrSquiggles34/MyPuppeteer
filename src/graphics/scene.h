#pragma once

#include "ofMain.h"
#include "sceneObject.h"

#include "boxObject.h"
#include "transformNode.h"

#include "../character/humanoidSkeleton.h"
#include "skeletonRenderer.h"

class Scene {
	public:
		void setup();
		void update(float deltaTime);
		void draw();

		void keyPressed(int key);

	private:
		// Initialize Objects
		ofEasyCam camera;

		HumanoidSkeleton skeleton;
		SkeletonRenderer skeletonRenderer;

		// Scene debugging
		bool showDebug = true;
		void drawDebugOverlay();
		void resetCamera();

		// Draw Axis
		void drawGrid();
		void drawAxes();
		void drawOrigin();

		void rotateJoint(const std::string & jointName, const glm::vec3 & axis, float degrees);


};
