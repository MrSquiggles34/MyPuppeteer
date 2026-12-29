#include "sceneObject.h"

//--------------------------------------------------------------
void SceneObject::addChild(std::unique_ptr<SceneObject> child) {
	if (child) {
		child->parent = this;
		children.push_back(std::move(child));
	}
}

//--------------------------------------------------------------
void SceneObject::drawGeometry() {
	// Default: no geometry.
}

//--------------------------------------------------------------
void SceneObject::draw() {
	ofPushMatrix();

	ofMultMatrix(getLocalMatrix());

	drawGeometry();

	for (const auto & child : children) {
		child->draw();
	}

	ofPopMatrix();
}

// Transformations ---------------------------------------------
glm::vec3 SceneObject::localToWorld(const glm::vec3 & point) const {
	glm::vec4 worldPoint = getWorldMatrix() * glm::vec4(point, 1.0f);

	return glm::vec3(worldPoint);
}

//--------------------------------------------------------------
glm::vec3 SceneObject::worldToLocal(const glm::vec3 & point) const {
	glm::mat4 inverseWorld = glm::inverse(getWorldMatrix());

	glm::vec4 localPoint = inverseWorld * glm::vec4(point, 1.0f);

	return glm::vec3(localPoint);
}

// Getters & Setters -------------------------------------------
void SceneObject::setPosition(const glm::vec3 & value) {
	position = value;
}

//--------------------------------------------------------------
void SceneObject::setRotation(const glm::quat & value) {
	rotation = glm::normalize(value);
}

//--------------------------------------------------------------
void SceneObject::setScale(const glm::vec3 & value) {
	scale = value;
}

//--------------------------------------------------------------
const glm::vec3 & SceneObject::getPosition() const {
	return position;
}

//--------------------------------------------------------------
const glm::quat & SceneObject::getRotation() const {
	return rotation;
}

//--------------------------------------------------------------
const glm::vec3 & SceneObject::getScale() const {
	return scale;
}

//--------------------------------------------------------------
glm::mat4 SceneObject::getLocalMatrix() const {
	glm::mat4 model(1.0f);
	model = glm::translate(model, position);
	model *= glm::mat4_cast(rotation);
	model = glm::scale(model, scale);
	return model;
}

//--------------------------------------------------------------

glm::mat4 SceneObject::getWorldMatrix() const {
	glm::mat4 local = getLocalMatrix();

	if (parent != nullptr) {
		return parent->getWorldMatrix() * local;
	}

	return local;
}

//-------------------------------------------------------------

const std::vector<std::unique_ptr<SceneObject>> &
SceneObject::getChildren() const {
	return children;
}

//-------------------------------------------------------------

glm::vec3 SceneObject::getWorldPosition() const {
	glm::vec4 worldPosition = getWorldMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

	return glm::vec3(worldPosition);
}

