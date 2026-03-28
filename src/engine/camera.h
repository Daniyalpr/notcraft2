#pragma once
#include "engine/window/config.h"

#include <glm/glm.hpp>

class Camera{
	public:
		glm::vec3 position;
		glm::vec3 front;
		glm::vec3 up{0.f, 1.f, 0.f};

		Camera(
			glm::vec3 startPosition,
			glm::vec3 startFront = glm::vec3(0.0f, 0.0f, -1.0f)
				);
        glm::mat4 getViewMat();
};
