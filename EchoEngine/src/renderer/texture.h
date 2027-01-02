#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers

class Texture
{


    public:

        GLuint TEXTURE_ID = 0;
        int WIDTH = 0, HEIGHT = 0, NR_CHANNELS = 0;

        // Constructor
        Texture();

        // Methods
        void setTextureOption(GLenum warp, GLint option);
        void setTextureData(const char* filePath, GLint type);
        void bind(unsigned int slot) const;
        void deleteTexture();
        GLuint getTextureId() const;

        
};

#endif
