#pragma once

#include "../character/skeleton.h"

class PuppeteerController {
public:
	explicit PuppeteerController(Skeleton & skeleton);

	// Head controls
	void setHeadYaw(float degrees);
	void setHeadPitch(float degrees);
	void setHeadRoll(float degrees);

	// Neck
	void setNeckYaw(float degrees);
	void setNeckPitch(float degrees);
	void setNeckRoll(float degrees);

	// Chest
	void setChestBend(float degrees);
	void setChestTwist(float degrees);
	void setChestSideBend(float degrees);

	// Spine controls
	void setSpineBend(float degrees);

	// Left arm
	void setLeftShoulderFlexion(float degrees);
	void setLeftShoulderAbduction(float degrees);
	void setLeftShoulderTwist(float degrees);
	void setLeftElbowBend(float degrees);

	// Right arm
	void setRightShoulderFlexion(float degrees);
	void setRightShoulderAbduction(float degrees);
	void setRightShoulderTwist(float degrees);
	void setRightElbowBend(float degrees);

	// Left wrist
	void setLeftWristFlexion(float degrees);
	void setLeftWristDeviation(float degrees);

	// Right wrist
	void setRightWristFlexion(float degrees);
	void setRightWristDeviation(float degrees);

	// Read control values
	float getHeadYaw() const;
	float getHeadPitch() const;
	float getHeadRoll() const;

	float getNeckYaw() const;
	float getNeckPitch() const;
	float getNeckRoll() const;

	float getChestBend() const;
	float getChestTwist() const;
	float getChestSideBend() const;

	float getSpineBend() const;

	float getLeftShoulderFlexion() const;
	float getLeftShoulderAbduction() const;
	float getLeftShoulderTwist() const;
	float getLeftElbowBend() const;

	float getRightShoulderFlexion() const;
	float getRightShoulderAbduction() const;
	float getRightShoulderTwist() const;
	float getRightElbowBend() const;

	float getLeftWristFlexion() const;
	float getLeftWristDeviation() const;

	float getRightWristFlexion() const;
	float getRightWristDeviation() const;

private:
	Skeleton & skeleton;

	// Current control values, in degrees
	float headYaw = 0.0f;
	float headPitch = 0.0f;
	float headRoll = 0.0f;

	// Neck
	float neckYaw = 0.0f;
	float neckPitch = 0.0f;
	float neckRoll = 0.0f;

	// Chest
	float chestBend = 0.0f;
	float chestTwist = 0.0f;
	float chestSideBend = 0.0f;

	float spineBend = 0.0f;

	// Left arm
	float leftShoulderFlexion = 0.0f;
	float leftShoulderAbduction = 0.0f;
	float leftShoulderTwist = 0.0f;
	float leftElbowBend = 0.0f;

	// Right arm
	float rightShoulderFlexion = 0.0f;
	float rightShoulderAbduction = 0.0f;
	float rightShoulderTwist = 0.0f;
	float rightElbowBend = 0.0f;

	// Left wrist
	float leftWristFlexion = 0.0f;
	float leftWristDeviation = 0.0f;

	// Right wrist
	float rightWristFlexion = 0.0f;
	float rightWristDeviation = 0.0f;

	void applyPose();
};



