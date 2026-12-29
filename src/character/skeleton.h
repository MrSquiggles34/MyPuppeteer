#pragma once

#include "joint.h"
#include <memory>

class Skeleton {
	public:
		Skeleton();

		// Joint look Up
		Joint * findJoint(const std::string & name);
		const Joint * findJoint(const std::string & name) const;

		// Getters & Setters
		Joint * getRoot();
		const Joint * getRoot() const;




		void draw();

	private:
		// Initializations
		std::unique_ptr<Joint> root;

		// Joint look up recursive helper
		Joint * findJointRecursive( Joint * joint, const std::string & name);
		const Joint * findJointRecursive(const Joint * joint, const std::string & name) const;
};
