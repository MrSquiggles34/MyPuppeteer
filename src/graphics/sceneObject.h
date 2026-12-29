#pragma once

#include "ofMain.h"

class SceneObject {
	public:
		virtual ~SceneObject() = default;

		void addChild(std::unique_ptr<SceneObject> child);

		void draw();

		// Transformations
		glm::vec3 localToWorld(const glm::vec3 & point) const;
		glm::vec3 worldToLocal(const glm::vec3 & point) const;

		// Getters & Setters
		void setPosition(const glm::vec3 & position);
		void setRotation(const glm::quat & rotation);
		void setScale(const glm::vec3 & scale);

		const glm::vec3 & getPosition() const;
		const glm::quat & getRotation() const;
		const glm::vec3 & getScale() const;

		glm::mat4 getLocalMatrix() const;
		glm::mat4 getWorldMatrix() const;

		glm::vec3 getWorldPosition() const;

		const std::vector<std::unique_ptr<SceneObject>> & getChildren() const;


	protected:
		virtual void drawGeometry() = 0;

	private:
		// Scene object properties
		glm::vec3 position { 0.0f };
		glm::quat rotation { 1.0f, 0.0f, 0.0f, 0.0f };
		glm::vec3 scale { 1.0f };

		// Scene object Hierarchy
		std::vector<std::unique_ptr<SceneObject>> children;
		SceneObject * parent = nullptr;
};
