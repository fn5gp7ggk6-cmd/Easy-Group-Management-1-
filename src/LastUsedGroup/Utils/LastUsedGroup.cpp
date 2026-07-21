#include "LastUsedGroup.hpp"

uint16_t lastUsedGroup = 0;

class $modify(GameObject) {
    int addToGroup(int id) {
        int ret = GameObject::addToGroup(id);
        if (ret != 1) return ret;

        lastUsedGroup = id;

        return ret;
    }
};