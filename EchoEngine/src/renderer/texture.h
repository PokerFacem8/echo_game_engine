#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers

class Texture
{
    private:
        unsigned int TEXTURE_ID;

    public:

        int WIDTH, HEIGHT, NR_CHANNELS;

        Texture();

        void setTextureOption(GLenum warp, GLint option);
        void setTextureData(const char* filePath, GLint type);
        void bind(unsigned int slot) const;
        unsigned int getTextureId() const;
        void deleteTexture();
};

#endif
