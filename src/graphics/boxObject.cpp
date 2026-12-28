#include "boxObject.h"

//--------------------------------------------------------------
BoxObject::BoxObject(float size)
	: size(size) {
}

//--------------------------------------------------------------
void BoxObject::drawGeometry() {
	ofSetColor(100, 180, 255);
	ofDrawBox(size);
}
