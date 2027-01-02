#ifndef SCENE_H
#define SCENE_H

#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <renderer/game_object.h>
    
class Scene {
    public:

        Scene(unsigned int id, std::string name) {
            this->id = id;
            this->name = name;
        }

        void addGameObject(const GameObject& obj) {
            gameObjects.push_back(obj);
        }

        std::vector<GameObject>& getGameObjects() {
            return gameObjects;
        }

        void removeGameObject(unsigned int id) {
            for (auto it = gameObjects.begin(); it != gameObjects.end(); ++it) {
                if (it->getId() == id) {
                    gameObjects.erase(it);
                    break;
                }
            }
        }

        GameObject* getGameObject(unsigned int id) {
            for (auto& obj : gameObjects) {
                if (obj.getId() == id) {
                    return &obj;
                }
            }
            return nullptr;
        }

        unsigned int getId() const {
            return id;
        }

        std::string getName() const {
            return name;
        }

        void setGameObjects(std::vector<GameObject>& objects) {
            gameObjects = objects;
        }

    private:
        unsigned int id;
        std::string name;
        std::vector<GameObject> gameObjects;
};

#endif