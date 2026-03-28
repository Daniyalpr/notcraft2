#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Game;
class GameInput {
    private:
        Game *game;
        float sensivity = 2.0f;
    public:
        GameInput(Game *game);
        static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
        static void mouseCallback(GLFWwindow *window, double xpos, double ypos);
        void process(GLFWwindow *window);
};
