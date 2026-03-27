#define STB_IMAGE_IMPLEMENTATION

#include "texture.h"

#include <stb/stb_image.h>
#include <GL/glew.h>

#include <iostream>

Texture::Texture(std::string texturePath){

        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        GLenum format, internalFormat;

        int width, height, numChannels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *imgData = stbi_load(texturePath.c_str(), &width, &height, &numChannels, 4);
        if (numChannels == 4) {
            format = GL_RGBA;
            internalFormat = GL_RGBA8;
        } else {
            format = GL_RGB;
            internalFormat = GL_RGB8;
        }

        if(imgData){
                glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, imgData);
                glGenerateMipmap(GL_TEXTURE_2D);
        }else{
                std::cout << "Couln't load the picture\n";
        }
        stbi_image_free(imgData);
}
Texture::~Texture(){
	glDeleteTextures(1, &textureID);
}
