#pragma once

#include "SceneObject.h"

class BoxObject : public SceneObject {
public:
	explicit BoxObject(float size = 100.0f);

protected:
	void drawGeometry() override;

private:
	float size;
};
