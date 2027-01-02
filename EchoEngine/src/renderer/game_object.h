#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <glm/glm.hpp>
#include <renderer/mesh.h>
#include <renderer/texture.h>
#include <renderer/shaders/shader.h>
#include <string>
    
class GameObject {
    public:

        GameObject(unsigned int id, std::string name) {
            this->id = id;
            this->name = name;
            this->mesh = nullptr;
            this->texture = nullptr;
        }

        void setMesh(Mesh* mesh) {
            this->mesh = mesh;
        }

        void setTexture(Texture* texture) {
            this->texture = texture;
        }

        Mesh* getMesh() {
            return this->mesh;
        }

        Texture* getTexture() {
            return this->texture;
        }

        unsigned int getId() {
            return this->id;
        }

        std::string getName() {
            return this->name;
        }

        glm::vec3 getPosition() {
            return this->position;
        }

        glm::vec3 getRotation() {
            return this->rotation;
        }

        glm::vec3 getScale() {
            return this->scale;
        }

        void setPosition(glm::vec3 position) {
            this->position = position;
        }

        void setRotation(glm::vec3 rotation) {
            this->rotation = rotation;
        }

        void setScale(glm::vec3 scale) {
            this->scale = scale;
        }

        void setShader(Shader* shader) {
            this->shader = shader;
        }

        Shader* getShader() {
            return this->shader;
        }
    
    private:
        unsigned int id;
        std::string name;
        Mesh* mesh;
        Texture* texture;
        Shader* shader;
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec3 scale = glm::vec3(1.0f);
};

#endif