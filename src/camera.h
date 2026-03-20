#pragma once
#include "config.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera{
	public:
		glm::vec3 camPos;
		glm::vec3 camFront;
		glm::vec3 camUp{0.f, 1.f, 0.f};

		glm::mat4 modelMat = glm::mat4(1.0f);
		glm::mat4 viewMat = glm::mat4(1.0f);
		glm::mat4 projectionMat = glm::mat4(1.0f);
		Camera(
			glm::vec3 camPos = glm::vec3(0.0f, 0.0f, 0.0f),
			glm::vec3 camFront = glm::vec3(0.0f, 0.0f, -1.0f)
				);
		void update_model_mat();
		void update_view_mat();
		void update_proj_mat();
};
