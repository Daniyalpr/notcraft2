#pragma once

#include "engine/camera.h"

#include <glm/fwd.hpp>

class Game;
class Player {
    private:
        Game *game;
        float speed = 8.0f;
        float boostValue = 3.0f;

    public:
        glm::vec3 position;
        Camera camera;
        Player() = default;
        Player(glm::vec3 startPosition, Game *game);
        bool boost = false;
        void moveRight();
        void moveLeft();
        void moveForward();
        void moveBackward();
        void moveUpward();
        void moveDownward();

        void rotate(float yaw, float pitch);
};
