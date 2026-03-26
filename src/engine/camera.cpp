#include "engine/window/config.h"
#include "engine/camera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Camera::Camera(glm::vec3 camPos, glm::vec3 camFront){
	this->camPos = camPos;
	this->camFront = camFront;
	update_view_mat();
}
void Camera::update_view_mat(){
	glm::mat4 view = glm::mat4(1.0f);
	view = glm::lookAt(this->camPos, this->camPos + this->camFront, this->camUp);
	this->viewMat = view;
}

