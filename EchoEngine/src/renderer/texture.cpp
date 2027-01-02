#include <renderer/texture.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>
#include <iostream>

Texture::Texture()
{
    glGenTextures(0, &TEXTURE_ID);
    WIDTH = 0;
    HEIGHT = 0;
    NR_CHANNELS = 0;
}

void Texture::setTextureOption(GLenum parameter, GLint option)
{
    glTexParameteri(GL_TEXTURE_2D, parameter, option);
}

void Texture::setTextureData(const char* filePath, GLint type) {
    stbi_set_flip_vertically_on_load(true);
    //Load and generate Texture
    unsigned char* data = stbi_load(filePath, &WIDTH, &HEIGHT, &NR_CHANNELS, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, type, WIDTH, HEIGHT, 0, type, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }

    //Free img form memory since its no longer needed
    stbi_image_free(data);
}

void Texture::bind(unsigned int slot)const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, TEXTURE_ID);
}

unsigned int Texture::getTextureId() const {
    return TEXTURE_ID;
}

void Texture::deleteTexture() {
    glDeleteTextures(1, &TEXTURE_ID);
}

