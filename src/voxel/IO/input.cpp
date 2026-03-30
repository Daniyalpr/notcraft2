#include "input.h"

#include "voxel/game.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

GameInput::GameInput(Game *game) : game(game)
{

}

void GameInput::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods){
    Game *game = static_cast<Game*>(glfwGetWindowUserPointer(window));

    if(key == GLFW_KEY_F3 && action == GLFW_PRESS){
        game->debugMode = !game->debugMode;
    }else if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
        game->stop();
    }
}
void GameInput::process(GLFWwindow *window){
    
    if(glfwGetKey(game->window.pointer, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS){
        game->player.boost = !game->player.boost;
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_SPACE) == GLFW_PRESS){
        game->player.moveUpward();
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
        game->player.moveDownward();
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_W) == GLFW_PRESS){
        game->player.moveForward();
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_S) == GLFW_PRESS){
        game->player.moveBackward();
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_A) == GLFW_PRESS){
        game->player.moveLeft();
    }
    if(glfwGetKey(game->window.pointer, GLFW_KEY_D) == GLFW_PRESS){
        game->player.moveRight();
    }
}


float yaw = -90.f, pitch = 0;
bool mouseMoved = false;
double lastX;
double lastY;
void GameInput::mouseCallback(GLFWwindow *window, double xpos, double ypos){
    if(!mouseMoved){
        lastX = xpos;
        lastY = ypos;
        mouseMoved = true;
        return;
    }
    double xoffset = xpos - lastX;
    double yoffset = ypos - lastY;

    Game *game = static_cast<Game*>(glfwGetWindowUserPointer(window));

    yaw += static_cast<float>(xoffset) * game->gameInput.sensivity * game->deltaTime;
    pitch -= static_cast<float>(yoffset) * game->gameInput.sensivity * game->deltaTime;


    game->player.rotate(yaw, pitch);
    lastX = xpos;
    lastY = ypos;
}
