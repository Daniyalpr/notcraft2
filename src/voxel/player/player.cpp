#include "player.h"

#include "engine/camera.h"
#include "voxel/game.h"

#include <glm/glm.hpp>

Player::Player(glm::vec3 startPosition, Game *game) :
    game(game),
    camera(Camera{startPosition}),
    position(startPosition)
{

};

void Player::moveRight(){
    glm::vec3 rightDirection = glm::normalize(glm::cross(camera.front, glm::vec3(0.f, 1.f, 0.f)));

    glm::vec3 move = speed * game->deltaTime * rightDirection * ((boost) ? boostValue : 1);
    position += move;
    this->camera.position += move;
};

void Player::moveLeft(){
    glm::vec3 leftDirection = glm::normalize(glm::cross(glm::vec3(0.f, 1.f, 0.f), camera.front));

    glm::vec3 move = speed * game->deltaTime * leftDirection * ((boost) ? boostValue : 1);
    position += move;
    this->camera.position += move;
};


void Player::moveForward(){
    glm::vec3 move = speed * game->deltaTime * camera.front * ((boost) ? boostValue : 1);
    position += move;
    this->camera.position += move;
};


void Player::moveBackward(){
    glm::vec3 move = speed * game->deltaTime * -camera.front * ((boost) ? boostValue : 1);
    position += move;
    this->camera.position += move;
};


void Player::moveUpward(){
    float move = speed * game->deltaTime * ((boost) ? boostValue : 1);
    position.y += move;
    this->camera.position.y += move;
};

void Player::moveDownward(){
    float move = -speed * game->deltaTime;
    position.y += move * ((boost) ? boostValue : 1);
    this->camera.position.y += move;
};

void Player::rotate(float yaw, float pitch){
    if(pitch > 89.f) pitch = 89.f;
    if(pitch < -89.f) pitch = -89.f;

    glm::vec3 direction;
    direction.x = glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch));
    direction.y = glm::sin(glm::radians(pitch));
    direction.z = glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch));

    camera.front = glm::normalize(direction);
};
