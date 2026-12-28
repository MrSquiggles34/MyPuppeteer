#pragma once

#include "ofMain.h"
#include "graphics/scene.h"

class ofApp : public ofBaseApp{

	public:
		void setup() override;
		void update() override;
		void draw() override;

		// Input events
		void keyPressed(int key) override;

	private:
		Scene scene;
};
