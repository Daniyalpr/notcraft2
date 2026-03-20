#include "config.h"
#include "camera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Camera::Camera(glm::vec3 camPos, glm::vec3 camFront){
	this->camPos = camPos;
	this->camFront = camFront;
	update_model_mat();
	update_view_mat();
	update_proj_mat();
}
void Camera::update_model_mat(){
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, this->camPos);
	this->modelMat = model;
}
void Camera::update_view_mat(){
	glm::mat4 view = glm::mat4(1.0f);
	view = glm::lookAt(this->camPos, this->camPos + this->camFront, this->camUp);
	this->viewMat = view;
}

void Camera::update_proj_mat(){
	glm::mat4 projection = glm::mat4(1.0f);
	projection = glm::perspective(glm::radians(45.0f), (float)config::screenW/(float)config::screenH, 0.1f, 100.f);
	this->projectionMat = projection;
}
