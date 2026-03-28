#include "engine/window/config.h"
#include "engine/camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

Camera::Camera(glm::vec3 startPosition, glm::vec3 startFront) : 
    position(startPosition), front(startFront)
{
}
glm::mat4 Camera::getViewMat(){
	glm::mat4 view = glm::mat4(1.0f);
	view = glm::lookAt(position, position + front, up);
    return view;
}

