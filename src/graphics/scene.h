#pragma once

#include "ofMain.h"
#include "ofxGui.h"

#include "sceneObject.h"

#include "boxObject.h"
#include "transformNode.h"

#include "../character/humanoidSkeleton.h"
#include "skeletonRenderer.h"
#include "../puppeteer/puppeteerController.h"

#include "../puppeteer/poseUtils.h"

class Scene {
	public:
		Scene();
		~Scene();

		void setup();
		void update(float deltaTime);
		void draw();

		void keyPressed(int key);

	private:
		// Initialize Objects
		ofEasyCam camera;

		HumanoidSkeleton skeleton;
		PuppeteerController puppeteerController;
		SkeletonRenderer skeletonRenderer;

		// GUI objectPanel
		ofxPanel puppeteerPanel;

		ofxGuiGroup headGroup;
		ofxGuiGroup neckGroup;
		ofxGuiGroup chestGroup;
		ofxGuiGroup torsoGroup;
		ofxGuiGroup leftArmGroup;
		ofxGuiGroup rightArmGroup;

		ofxFloatSlider headYawSlider;
		ofxFloatSlider headPitchSlider;
		ofxFloatSlider headRollSlider;
		ofxFloatSlider spineBendSlider;

		// Neck sliders
		ofxFloatSlider neckYawSlider;
		ofxFloatSlider neckPitchSlider;
		ofxFloatSlider neckRollSlider;

		// Chest sliders
		ofxFloatSlider chestBendSlider;
		ofxFloatSlider chestTwistSlider;
		ofxFloatSlider chestSideBendSlider;

		ofxFloatSlider leftShoulderFlexionSlider;
		ofxFloatSlider leftShoulderAbductionSlider;
		ofxFloatSlider leftShoulderTwistSlider;
		ofxFloatSlider leftElbowBendSlider;

		ofxFloatSlider rightShoulderFlexionSlider;
		ofxFloatSlider rightShoulderAbductionSlider;
		ofxFloatSlider rightShoulderTwistSlider;
		ofxFloatSlider rightElbowBendSlider;

		ofxFloatSlider leftWristFlexionSlider;
		ofxFloatSlider leftWristDeviationSlider;

		ofxFloatSlider rightWristFlexionSlider;
		ofxFloatSlider rightWristDeviationSlider;

		Pose testPose;

		// GUI functions
		void setupPuppeteerGui();

		void onHeadYawChanged(float & value);
		void onHeadPitchChanged(float & value);
		void onHeadRollChanged(float & value);
		void onSpineBendChanged(float & value);

		void onNeckYawChanged(float & value);
		void onNeckPitchChanged(float & value);
		void onNeckRollChanged(float & value);

		void onChestBendChanged(float & value);
		void onChestTwistChanged(float & value);
		void onChestSideBendChanged(float & value);

		void onLeftShoulderFlexionChanged(float & value);
		void onLeftShoulderAbductionChanged(float & value);
		void onLeftShoulderTwistChanged(float & value);
		void onLeftElbowBendChanged(float & value);

		void onRightShoulderFlexionChanged(float & value);
		void onRightShoulderAbductionChanged(float & value);
		void onRightShoulderTwistChanged(float & value);
		void onRightElbowBendChanged(float & value);

		void onLeftWristFlexionChanged(float & value);
		void onLeftWristDeviationChanged(float & value);
		void onRightWristFlexionChanged(float & value);
		void onRightWristDeviationChanged(float & value);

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
