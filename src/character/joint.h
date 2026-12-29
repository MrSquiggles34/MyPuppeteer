#pragma once

#include "../graphics/sceneObject.h"
#include <string>

class Joint : public SceneObject {
public:
	explicit Joint(const std::string & name);

	const std::string & getName() const;

protected:
	void drawGeometry() override;

private:
	std::string name;
};
