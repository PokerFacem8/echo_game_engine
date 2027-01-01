#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <glm/glm.hpp>
#include <renderer/mesh.h>
#include <renderer/texture.h>
    
class GameObject {
    public:
        Mesh* mesh;
        Texture* texture;
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec3 scale = glm::vec3(1.0f);
};

#endif